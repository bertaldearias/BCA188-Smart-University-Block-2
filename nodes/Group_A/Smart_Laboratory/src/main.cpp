
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"
#include "esp_err.h"
#include "esp_wifi.h"
#include "esp_crt_bundle.h"
#include "mqtt_client.h"
#include "nvs_flash.h"

#if __has_include("secrets.h")
#include "secrets.h"
#elif __has_include("mqtt_config.local.h")
#include "mqtt_config.local.h"
#else
#include "mqtt_config.example.h"
#endif

#define MQ2_GPIO GPIO_NUM_34
#define DHT11_GPIO GPIO_NUM_4

#define BUZZER_GPIO GPIO_NUM_25
#define RED_LED_GPIO GPIO_NUM_26
#define GREEN_LED_GPIO GPIO_NUM_27

#define MQ2_THRESHOLD 1800
#define TEMPERATURE_THRESHOLD 50.0f

#define MONITOR_INTERVAL_MS 2000
#define MQTT_CONNECTED_BIT BIT0

static const char *TAG = "SMART_LAB";

static adc_oneshot_unit_handle_t adc_handle;
static EventGroupHandle_t mqtt_event_group;
static esp_mqtt_client_handle_t mqtt_client;

static char temperature_topic[128];
static char humidity_topic[128];
static char smoke_topic[128];

static void mqtt_event_handler(
    void *handler_args,
    esp_event_base_t base,
    int32_t event_id,
    void *event_data
)
{
    (void)handler_args;
    (void)base;
    (void)event_data;

    if (event_id == MQTT_EVENT_CONNECTED) {
        xEventGroupSetBits(mqtt_event_group, MQTT_CONNECTED_BIT);
        ESP_LOGI(TAG, "Connected to MQTT broker");
    } else if (event_id == MQTT_EVENT_DISCONNECTED) {
        xEventGroupClearBits(mqtt_event_group, MQTT_CONNECTED_BIT);
        ESP_LOGW(TAG, "Disconnected from MQTT broker; reconnecting");
    } else if (event_id == MQTT_EVENT_ERROR) {
        ESP_LOGE(TAG, "MQTT client reported a connection error");
    }
}

static void start_mqtt_client()
{
    if (mqtt_client != NULL) {
        return;
    }

    snprintf(
        temperature_topic,
        sizeof(temperature_topic),
        "%s/test/n01/temperature",
        MQTT_TOPIC_PREFIX
    );

    snprintf(
        humidity_topic,
        sizeof(humidity_topic),
        "%s/test/n01/humidity",
        MQTT_TOPIC_PREFIX
    );

    snprintf(
        smoke_topic,
        sizeof(smoke_topic),
        "%s/test/n01/smoke",
        MQTT_TOPIC_PREFIX
    );

    esp_mqtt_client_config_t config = {};
    config.broker.address.uri = MQTT_BROKER_URI;
    config.broker.verification.crt_bundle_attach = esp_crt_bundle_attach;

    if (MQTT_USERNAME[0] != '\0') {
        config.credentials.username = MQTT_USERNAME;
    }

    if (MQTT_PASSWORD[0] != '\0') {
        config.credentials.authentication.password = MQTT_PASSWORD;
    }

    mqtt_client = esp_mqtt_client_init(&config);

    if (mqtt_client == NULL) {
        ESP_LOGE(TAG, "Could not create MQTT client");
        return;
    }

    esp_err_t err = esp_mqtt_client_register_event(
        mqtt_client,
        MQTT_EVENT_ANY,
        mqtt_event_handler,
        NULL
    );

    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Could not register MQTT event handler: %s", esp_err_to_name(err));
        esp_mqtt_client_destroy(mqtt_client);
        mqtt_client = NULL;
        return;
    }

    err = esp_mqtt_client_start(mqtt_client);

    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Could not start MQTT client: %s", esp_err_to_name(err));
        esp_mqtt_client_destroy(mqtt_client);
        mqtt_client = NULL;
        return;
    }

    ESP_LOGI(TAG, "Node 1 temperature topic: %s", temperature_topic);
    ESP_LOGI(TAG, "Node 1 humidity topic: %s", humidity_topic);
    ESP_LOGI(TAG, "Node 1 smoke topic: %s", smoke_topic);
}

static void wifi_event_handler(
    void *handler_args,
    esp_event_base_t event_base,
    int32_t event_id,
    void *event_data
)
{
    (void)handler_args;

    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        ESP_LOGW(TAG, "Wi-Fi disconnected; reconnecting");

        esp_err_t err = esp_wifi_connect();

        if (err != ESP_OK) {
            ESP_LOGE(TAG, "Could not reconnect to Wi-Fi: %s", esp_err_to_name(err));
        }
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;

        ESP_LOGI(TAG, "Wi-Fi connected with IP: " IPSTR, IP2STR(&event->ip_info.ip));

        start_mqtt_client();
    }
}

static void start_wifi()
{
    if (WIFI_SSID[0] == '\0') {
        ESP_LOGE(TAG, "Wi-Fi SSID is not configured");
        return;
    }

    static_assert(sizeof(WIFI_SSID) <= 33, "Wi-Fi SSID must be at most 32 bytes");
    static_assert(sizeof(WIFI_PASSWORD) <= 65, "Wi-Fi password must be at most 64 bytes");

    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    esp_netif_create_default_wifi_sta();

    wifi_init_config_t init_config = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&init_config));

    ESP_ERROR_CHECK(
        esp_event_handler_register(
            WIFI_EVENT,
            ESP_EVENT_ANY_ID,
            wifi_event_handler,
            NULL
        )
    );

    ESP_ERROR_CHECK(
        esp_event_handler_register(
            IP_EVENT,
            IP_EVENT_STA_GOT_IP,
            wifi_event_handler,
            NULL
        )
    );

    wifi_config_t wifi_config = {};

    memcpy(wifi_config.sta.ssid, WIFI_SSID, sizeof(WIFI_SSID) - 1);
    memcpy(wifi_config.sta.password, WIFI_PASSWORD, sizeof(WIFI_PASSWORD) - 1);

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_ERROR_CHECK(esp_wifi_connect());
}

static void configure_outputs()
{
    gpio_config_t config = {};

    config.pin_bit_mask =
        (1ULL << BUZZER_GPIO) |
        (1ULL << RED_LED_GPIO) |
        (1ULL << GREEN_LED_GPIO);

    config.mode = GPIO_MODE_OUTPUT;
    config.pull_up_en = GPIO_PULLUP_DISABLE;
    config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    config.intr_type = GPIO_INTR_DISABLE;

    ESP_ERROR_CHECK(gpio_config(&config));

    gpio_set_level(BUZZER_GPIO, 0);
    gpio_set_level(RED_LED_GPIO, 0);
    gpio_set_level(GREEN_LED_GPIO, 1);
}

static void configure_mq2()
{
    adc_oneshot_unit_init_cfg_t unit_config = {};
    unit_config.unit_id = ADC_UNIT_1;

    ESP_ERROR_CHECK(
        adc_oneshot_new_unit(&unit_config, &adc_handle)
    );

    adc_oneshot_chan_cfg_t channel_config = {};
    channel_config.atten = ADC_ATTEN_DB_12;
    channel_config.bitwidth = ADC_BITWIDTH_DEFAULT;

    ESP_ERROR_CHECK(
        adc_oneshot_config_channel(
            adc_handle,
            ADC_CHANNEL_6,
            &channel_config
        )
    );
}

static int read_mq2()
{
    int raw_value = 0;
    int total = 0;

    for (int i = 0; i < 10; i++) {
        ESP_ERROR_CHECK(
            adc_oneshot_read(
                adc_handle,
                ADC_CHANNEL_6,
                &raw_value
            )
        );

        total += raw_value;
        vTaskDelay(pdMS_TO_TICKS(10));
    }

    return total / 10;
}

static bool wait_for_level(int level, int timeout_us)
{
    int64_t start = esp_timer_get_time();

    while (gpio_get_level(DHT11_GPIO) != level) {
        if ((esp_timer_get_time() - start) > timeout_us) {
            return false;
        }
    }

    return true;
}

static bool read_dht11(float *temperature, float *humidity)
{
    uint8_t data[5] = {};

    gpio_set_direction(DHT11_GPIO, GPIO_MODE_OUTPUT_OD);
    gpio_set_level(DHT11_GPIO, 0);

    esp_rom_delay_us(20000);

    gpio_set_level(DHT11_GPIO, 1);
    esp_rom_delay_us(30);

    gpio_set_direction(DHT11_GPIO, GPIO_MODE_INPUT);

    if (!wait_for_level(0, 120)) return false;
    if (!wait_for_level(1, 120)) return false;
    if (!wait_for_level(0, 120)) return false;

    for (int i = 0; i < 40; i++) {
        if (!wait_for_level(1, 100)) return false;

        int64_t start = esp_timer_get_time();

        if (!wait_for_level(0, 100)) return false;

        int64_t pulse_length = esp_timer_get_time() - start;

        data[i / 8] <<= 1;

        if (pulse_length > 40) {
            data[i / 8] |= 1;
        }
    }

    uint8_t checksum =
        (data[0] + data[1] + data[2] + data[3]) & 0xFF;

    if (checksum != data[4]) {
        return false;
    }

    *humidity = data[0] + (data[1] / 10.0f);
    *temperature = data[2] + (data[3] / 10.0f);

    if (data[2] & 0x80) {
        *temperature = -*temperature;
    }

    if (*humidity > 100.0f || *temperature < -20.0f || *temperature > 60.0f) {
        return false;
    }

    return true;
}

static void update_alerts(bool alert)
{
    gpio_set_level(BUZZER_GPIO, alert ? 1 : 0);
    gpio_set_level(RED_LED_GPIO, alert ? 1 : 0);
    gpio_set_level(GREEN_LED_GPIO, alert ? 0 : 1);
}

static void publish_node1_data(
    int smoke_value,
    bool smoke_alert,
    bool dht_valid,
    float temperature,
    float humidity
)
{
    if (mqtt_client == NULL) {
        return;
    }

    if ((xEventGroupGetBits(mqtt_event_group) & MQTT_CONNECTED_BIT) == 0) {
        return;
    }

    char value[16];

    if (dht_valid) {
        snprintf(value, sizeof(value), "%.1f", temperature);

        int temperature_id = esp_mqtt_client_publish(
            mqtt_client,
            temperature_topic,
            value,
            0,
            1,
            0
        );

        if (temperature_id < 0) {
            ESP_LOGE(TAG, "Temperature publish failed");
        } else {
            ESP_LOGI(TAG, "Published Node 1 temperature: %s", value);
        }

        snprintf(value, sizeof(value), "%.1f", humidity);

        int humidity_id = esp_mqtt_client_publish(
            mqtt_client,
            humidity_topic,
            value,
            0,
            1,
            0
        );

        if (humidity_id < 0) {
            ESP_LOGE(TAG, "Humidity publish failed");
        } else {
            ESP_LOGI(TAG, "Published Node 1 humidity: %s", value);
        }
    } else {
        ESP_LOGW(TAG, "DHT11 invalid; temperature and humidity not published");
    }

    const char *smoke_value_text = smoke_alert ? "true" : "false";

    int smoke_id = esp_mqtt_client_publish(
        mqtt_client,
        smoke_topic,
        smoke_value_text,
        0,
        1,
        0
    );

    if (smoke_id < 0) {
        ESP_LOGE(TAG, "Smoke status publish failed");
    } else {
        ESP_LOGI(TAG, "Published Node 1 smoke status: %s", smoke_value_text);
    }
}

extern "C" void app_main(void)
{
    ESP_LOGI(TAG, "Application entered");

    configure_outputs();
    ESP_LOGI(TAG, "Outputs configured");

    configure_mq2();
    ESP_LOGI(TAG, "MQ-2 ADC configured");

    ESP_LOGI(TAG, "Smart Laboratory Monitoring Started");

    mqtt_event_group = xEventGroupCreate();

    if (mqtt_event_group == NULL) {
        ESP_LOGE(TAG, "Could not create MQTT event group");
        return;
    }

    start_wifi();

    vTaskDelay(pdMS_TO_TICKS(2000));

    while (true) {
        int smoke_value = read_mq2();

        float temperature = 0;
        float humidity = 0;

        bool dht_valid = read_dht11(&temperature, &humidity);

        bool smoke_alert = smoke_value >= MQ2_THRESHOLD;

        bool temperature_alert =
            dht_valid &&
            temperature >= TEMPERATURE_THRESHOLD;

        bool alert = smoke_alert || temperature_alert;

        ESP_LOGI(
            TAG,
            "MQ-2 Raw Reading: %d",
            smoke_value
        );

        if (dht_valid) {
            ESP_LOGI(
                TAG,
                "DHT11 Temperature: %.1f C | Humidity: %.1f%%",
                temperature,
                humidity
            );
        } else {
            ESP_LOGW(TAG, "DHT11 reading failed");
        }

        ESP_LOGI(
            TAG,
            "Smoke Alert: %s | High Temperature: %s",
            smoke_alert ? "YES" : "NO",
            temperature_alert ? "YES" : "NO"
        );

        ESP_LOGI(
            TAG,
            "Overall Status: %s",
            alert ? "WARNING" : "NORMAL"
        );

        update_alerts(alert);

        publish_node1_data(
            smoke_value,
            smoke_alert,
            dht_valid,
            temperature,
            humidity
        );

        vTaskDelay(pdMS_TO_TICKS(MONITOR_INTERVAL_MS));
    }
}
