
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_adc/adc_oneshot.h"

#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_timer.h"
#include "esp_err.h"
#include "esp_wifi.h"
#include "esp_mac.h"
#include "esp_rom_sys.h"

#include "mqtt_client.h"
#include "nvs_flash.h"

#if __has_include("secrets.h")
#include "secrets.h"
#elif __has_include("mqtt_config.local.h")
#include "mqtt_config.local.h"
#else
#include "mqtt_config.example.h"
#endif

// ==========================================
// GROUP A - SMART LABORATORY
// ==========================================

// MQ-2 gas sensor
#define MQ2_GPIO GPIO_NUM_34
#define MQ2_ADC_CHANNEL ADC_CHANNEL_6

// DHT11 temperature and humidity
#define DHT11_GPIO GPIO_NUM_4

// Warning devices
#define BUZZER_GPIO GPIO_NUM_25
#define RED_LED_GPIO GPIO_NUM_26
#define GREEN_LED_GPIO GPIO_NUM_27

// MQ-2 and temperature thresholds
#define MQ2_THRESHOLD 1800
#define TEMPERATURE_THRESHOLD 50.0f

// Monitoring
#define MONITOR_INTERVAL_MS 2000
#define MQ2_SAMPLE_COUNT 10

// Passive buzzer PWM configuration
#define BUZZER_FREQUENCY 2000
#define BUZZER_RESOLUTION LEDC_TIMER_10_BIT
#define BUZZER_CHANNEL LEDC_CHANNEL_0
#define BUZZER_TIMER LEDC_TIMER_0
#define BUZZER_DUTY 512

// MQTT
#define MQTT_CONNECTED_BIT BIT0

static const char *TAG = "SMART_LAB_GROUP_A";

// ==========================================
// GLOBAL VARIABLES
// ==========================================

static adc_oneshot_unit_handle_t adc_handle = NULL;

static EventGroupHandle_t mqtt_event_group = NULL;

static esp_mqtt_client_handle_t mqtt_client = NULL;

static uint8_t device_mac[6];

static char telemetry_topic[160];

// ==========================================
// MQTT EVENT HANDLER
// ==========================================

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

    switch (event_id) {

        case MQTT_EVENT_CONNECTED:

            xEventGroupSetBits(
                mqtt_event_group,
                MQTT_CONNECTED_BIT
            );

            ESP_LOGI(TAG, "MQTT connected");

            ESP_LOGI(
                TAG,
                "Telemetry topic: %s",
                telemetry_topic
            );

            break;

        case MQTT_EVENT_DISCONNECTED:

            xEventGroupClearBits(
                mqtt_event_group,
                MQTT_CONNECTED_BIT
            );

            ESP_LOGW(
                TAG,
                "MQTT disconnected"
            );

            break;

        case MQTT_EVENT_ERROR:

            ESP_LOGE(
                TAG,
                "MQTT connection error"
            );

            break;

        default:
            break;
    }
}

// ==========================================
// START MQTT CLIENT
// ==========================================

static void start_mqtt_client()
{
    if (mqtt_client != NULL) {
        return;
    }

    snprintf(
        telemetry_topic,
        sizeof(telemetry_topic),
        "%s/%02x%02x%02x%02x%02x%02x/telemetry",
        MQTT_TOPIC_PREFIX,
        device_mac[0],
        device_mac[1],
        device_mac[2],
        device_mac[3],
        device_mac[4],
        device_mac[5]
    );

    esp_mqtt_client_config_t config = {};

    config.broker.address.uri = MQTT_BROKER_URI;

    if (MQTT_USERNAME[0] != '\0') {
        config.credentials.username = MQTT_USERNAME;
    }

    if (MQTT_PASSWORD[0] != '\0') {
        config.credentials.authentication.password =
            MQTT_PASSWORD;
    }

    mqtt_client = esp_mqtt_client_init(&config);

    if (mqtt_client == NULL) {
        ESP_LOGE(TAG, "MQTT initialization failed");
        return;
    }

    esp_err_t err = esp_mqtt_client_register_event(
        mqtt_client,
        MQTT_EVENT_ANY,
        mqtt_event_handler,
        NULL
    );

    if (err != ESP_OK) {

        ESP_LOGE(
            TAG,
            "MQTT event registration failed: %s",
            esp_err_to_name(err)
        );

        esp_mqtt_client_destroy(mqtt_client);
        mqtt_client = NULL;

        return;
    }

    err = esp_mqtt_client_start(mqtt_client);

    if (err != ESP_OK) {

        ESP_LOGE(
            TAG,
            "MQTT startup failed: %s",
            esp_err_to_name(err)
        );

        esp_mqtt_client_destroy(mqtt_client);
        mqtt_client = NULL;

        return;
    }

    ESP_LOGI(TAG, "MQTT client started");
}

// ==========================================
// WIFI EVENT HANDLER
// ==========================================

static void wifi_event_handler(
    void *handler_args,
    esp_event_base_t event_base,
    int32_t event_id,
    void *event_data
)
{
    (void)handler_args;

    if (
        event_base == WIFI_EVENT &&
        event_id == WIFI_EVENT_STA_DISCONNECTED
    ) {

        ESP_LOGW(
            TAG,
            "Wi-Fi disconnected. Reconnecting..."
        );

        esp_err_t err = esp_wifi_connect();

        if (err != ESP_OK) {

            ESP_LOGE(
                TAG,
                "Wi-Fi reconnect failed: %s",
                esp_err_to_name(err)
            );
        }

    } else if (
        event_base == IP_EVENT &&
        event_id == IP_EVENT_STA_GOT_IP
    ) {

        ip_event_got_ip_t *event =
            (ip_event_got_ip_t *)event_data;

        ESP_LOGI(
            TAG,
            "Wi-Fi connected. IP: " IPSTR,
            IP2STR(&event->ip_info.ip)
        );

        start_mqtt_client();
    }
}

// ==========================================
// START WIFI
// ==========================================

static void start_wifi()
{
    if (WIFI_SSID[0] == '\0') {

        ESP_LOGE(
            TAG,
            "Wi-Fi SSID is not configured"
        );

        return;
    }

    esp_err_t err = nvs_flash_init();

    if (
        err == ESP_ERR_NVS_NO_FREE_PAGES ||
        err == ESP_ERR_NVS_NEW_VERSION_FOUND
    ) {

        ESP_ERROR_CHECK(nvs_flash_erase());
        ESP_ERROR_CHECK(nvs_flash_init());

    } else {

        ESP_ERROR_CHECK(err);
    }

    ESP_ERROR_CHECK(esp_netif_init());

    ESP_ERROR_CHECK(esp_event_loop_create_default());

    esp_netif_create_default_wifi_sta();

    wifi_init_config_t init_config =
        WIFI_INIT_CONFIG_DEFAULT();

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

    strlcpy(
        (char *)wifi_config.sta.ssid,
        WIFI_SSID,
        sizeof(wifi_config.sta.ssid)
    );

    strlcpy(
        (char *)wifi_config.sta.password,
        WIFI_PASSWORD,
        sizeof(wifi_config.sta.password)
    );

    ESP_ERROR_CHECK(
        esp_wifi_set_mode(WIFI_MODE_STA)
    );

    ESP_ERROR_CHECK(
        esp_wifi_set_config(
            WIFI_IF_STA,
            &wifi_config
        )
    );

    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_ERROR_CHECK(esp_wifi_connect());

    ESP_LOGI(TAG, "Connecting to Wi-Fi...");
}

// ==========================================
// CONFIGURE LEDS
// ==========================================

static void configure_outputs()
{
    gpio_config_t config = {};

    config.pin_bit_mask =
        (1ULL << RED_LED_GPIO) |
        (1ULL << GREEN_LED_GPIO);

    config.mode = GPIO_MODE_OUTPUT;

    config.pull_up_en = GPIO_PULLUP_DISABLE;

    config.pull_down_en = GPIO_PULLDOWN_DISABLE;

    config.intr_type = GPIO_INTR_DISABLE;

    ESP_ERROR_CHECK(gpio_config(&config));

    gpio_set_level(RED_LED_GPIO, 0);

    gpio_set_level(GREEN_LED_GPIO, 1);

    ESP_LOGI(TAG, "LEDs configured");
}

// ==========================================
// CONFIGURE PASSIVE BUZZER
// ==========================================

static void configure_buzzer()
{
    ledc_timer_config_t timer_config = {};

    timer_config.speed_mode = LEDC_LOW_SPEED_MODE;

    timer_config.duty_resolution =
        BUZZER_RESOLUTION;

    timer_config.timer_num = BUZZER_TIMER;

    timer_config.freq_hz = BUZZER_FREQUENCY;

    timer_config.clk_cfg = LEDC_AUTO_CLK;

    ESP_ERROR_CHECK(
        ledc_timer_config(&timer_config)
    );

    ledc_channel_config_t channel_config = {};

    channel_config.gpio_num = BUZZER_GPIO;

    channel_config.speed_mode = LEDC_LOW_SPEED_MODE;

    channel_config.channel = BUZZER_CHANNEL;

    channel_config.intr_type = LEDC_INTR_DISABLE;

    channel_config.timer_sel = BUZZER_TIMER;

    channel_config.duty = 0;

    channel_config.hpoint = 0;

    ESP_ERROR_CHECK(
        ledc_channel_config(&channel_config)
    );

    ESP_LOGI(
        TAG,
        "Passive buzzer configured at %d Hz",
        BUZZER_FREQUENCY
    );
}

// ==========================================
// BUZZER CONTROL
// ==========================================

static void buzzer_on()
{
    ESP_ERROR_CHECK(
        ledc_set_duty(
            LEDC_LOW_SPEED_MODE,
            BUZZER_CHANNEL,
            BUZZER_DUTY
        )
    );

    ESP_ERROR_CHECK(
        ledc_update_duty(
            LEDC_LOW_SPEED_MODE,
            BUZZER_CHANNEL
        )
    );
}

static void buzzer_off()
{
    ESP_ERROR_CHECK(
        ledc_set_duty(
            LEDC_LOW_SPEED_MODE,
            BUZZER_CHANNEL,
            0
        )
    );

    ESP_ERROR_CHECK(
        ledc_update_duty(
            LEDC_LOW_SPEED_MODE,
            BUZZER_CHANNEL
        )
    );
}

// ==========================================
// CONFIGURE MQ-2
// ==========================================

static void configure_mq2()
{
    adc_oneshot_unit_init_cfg_t unit_config = {};

    unit_config.unit_id = ADC_UNIT_1;

    ESP_ERROR_CHECK(
        adc_oneshot_new_unit(
            &unit_config,
            &adc_handle
        )
    );

    adc_oneshot_chan_cfg_t channel_config = {};

    channel_config.atten = ADC_ATTEN_DB_12;

    channel_config.bitwidth = ADC_BITWIDTH_DEFAULT;

    ESP_ERROR_CHECK(
        adc_oneshot_config_channel(
            adc_handle,
            MQ2_ADC_CHANNEL,
            &channel_config
        )
    );

    ESP_LOGI(TAG, "MQ-2 configured on GPIO 34");
}

// ==========================================
// READ MQ-2
// ==========================================

static bool read_mq2(int *sensor_value)
{
    int raw_value = 0;

    int total = 0;

    for (int i = 0; i < MQ2_SAMPLE_COUNT; i++) {

        esp_err_t err = adc_oneshot_read(
            adc_handle,
            MQ2_ADC_CHANNEL,
            &raw_value
        );

        if (err != ESP_OK) {

            ESP_LOGE(
                TAG,
                "MQ-2 read failed: %s",
                esp_err_to_name(err)
            );

            return false;
        }

        total += raw_value;

        vTaskDelay(pdMS_TO_TICKS(10));
    }

    *sensor_value = total / MQ2_SAMPLE_COUNT;

    return true;
}

// ==========================================
// DHT11 SIGNAL READING
// ==========================================

static bool wait_for_level(
    int level,
    int timeout_us
)
{
    int64_t start = esp_timer_get_time();

    while (gpio_get_level(DHT11_GPIO) != level) {

        if (
            esp_timer_get_time() - start >
            timeout_us
        ) {
            return false;
        }
    }

    return true;
}

// ==========================================
// READ DHT11
// ==========================================

static bool read_dht11(
    float *temperature,
    float *humidity
)
{
    uint8_t data[5] = {};

    // Send DHT11 start signal

    gpio_set_direction(
        DHT11_GPIO,
        GPIO_MODE_OUTPUT_OD
    );

    gpio_set_level(DHT11_GPIO, 0);

    esp_rom_delay_us(20000);

    gpio_set_level(DHT11_GPIO, 1);

    esp_rom_delay_us(30);

    // Receive sensor response

    gpio_set_direction(
        DHT11_GPIO,
        GPIO_MODE_INPUT
    );

    gpio_set_pull_mode(
        DHT11_GPIO,
        GPIO_PULLUP_ONLY
    );

    if (!wait_for_level(0, 120)) return false;

    if (!wait_for_level(1, 120)) return false;

    if (!wait_for_level(0, 120)) return false;

    // Read 40 bits

    for (int i = 0; i < 40; i++) {

        if (!wait_for_level(1, 100)) {
            return false;
        }

        int64_t start = esp_timer_get_time();

        if (!wait_for_level(0, 100)) {
            return false;
        }

        int64_t pulse_length =
            esp_timer_get_time() - start;

        data[i / 8] <<= 1;

        if (pulse_length > 40) {
            data[i / 8] |= 1;
        }
    }

    // Check checksum

    uint8_t checksum =
        (data[0] + data[1] + data[2] + data[3])
        & 0xFF;

    if (checksum != data[4]) {
        ESP_LOGW(TAG, "DHT11 checksum failed");
        return false;
    }

    // Extract readings

    *humidity =
        data[0] + (data[1] / 10.0f);

    *temperature =
        data[2] + (data[3] / 10.0f);

    if (data[2] & 0x80) {
        *temperature = -*temperature;
    }

    if (
        *humidity > 100.0f ||
        *temperature < -20.0f ||
        *temperature > 60.0f
    ) {
        return false;
    }

    return true;
}

// ==========================================
// SENSOR CLASSIFICATION
// ==========================================

static const char *get_smoke_status(int gas_value)
{
    return gas_value >= MQ2_THRESHOLD
        ? "WARNING"
        : "NORMAL";
}

static const char *get_temperature_status(
    float temperature,
    bool valid
)
{
    if (!valid) {
        return "INVALID";
    }

    return temperature >= TEMPERATURE_THRESHOLD
        ? "HIGH"
        : "NORMAL";
}

// ==========================================
// UPDATE BUZZER AND LEDS
// ==========================================

static void update_alerts(bool alert)
{
    if (alert) {

        buzzer_on();

        gpio_set_level(RED_LED_GPIO, 1);

        gpio_set_level(GREEN_LED_GPIO, 0);

        ESP_LOGW(
            TAG,
            "WARNING! Hazardous condition threshold exceeded"
        );

    } else {

        buzzer_off();

        gpio_set_level(RED_LED_GPIO, 0);

        gpio_set_level(GREEN_LED_GPIO, 1);
    }
}

// ==========================================
// PUBLISH MQTT JSON TELEMETRY
// ==========================================

static void publish_telemetry(
    int gas_value,
    bool dht_valid,
    float temperature,
    float humidity,
    bool overall_alert
)
{
    if (mqtt_client == NULL) {
        ESP_LOGW(TAG, "MQTT client unavailable");
        return;
    }

    if (
        (xEventGroupGetBits(mqtt_event_group)
        & MQTT_CONNECTED_BIT) == 0
    ) {
        ESP_LOGW(TAG, "MQTT not connected");
        return;
    }

    char payload[400];

    const char *smoke_status =
        get_smoke_status(gas_value);

    const char *temperature_status =
        get_temperature_status(
            temperature,
            dht_valid
        );

    int64_t timestamp_ms =
        esp_timer_get_time() / 1000;

    if (dht_valid) {

        snprintf(
            payload,
            sizeof(payload),

            "{"
                "\"node\":\"n01\","
                "\"device_mac\":\"%02x%02x%02x%02x%02x%02x\","
                "\"gas_raw\":%d,"
                "\"smoke_status\":\"%s\","
                "\"temperature\":%.1f,"
                "\"humidity\":%.1f,"
                "\"temperature_status\":\"%s\","
                "\"alert\":%s,"
                "\"timestamp_ms\":%lld"
            "}",

            device_mac[0],
            device_mac[1],
            device_mac[2],
            device_mac[3],
            device_mac[4],
            device_mac[5],

            gas_value,
            smoke_status,
            temperature,
            humidity,
            temperature_status,

            overall_alert ? "true" : "false",

            (long long)timestamp_ms
        );

    } else {

        snprintf(
            payload,
            sizeof(payload),

            "{"
                "\"node\":\"n01\","
                "\"device_mac\":\"%02x%02x%02x%02x%02x%02x\","
                "\"gas_raw\":%d,"
                "\"smoke_status\":\"%s\","
                "\"temperature\":null,"
                "\"humidity\":null,"
                "\"temperature_status\":\"INVALID\","
                "\"alert\":%s,"
                "\"timestamp_ms\":%lld"
            "}",

            device_mac[0],
            device_mac[1],
            device_mac[2],
            device_mac[3],
            device_mac[4],
            device_mac[5],

            gas_value,
            smoke_status,

            overall_alert ? "true" : "false",

            (long long)timestamp_ms
        );
    }

    int message_id = esp_mqtt_client_publish(
        mqtt_client,
        telemetry_topic,
        payload,
        0,
        1,
        0
    );

    if (message_id < 0) {

        ESP_LOGE(TAG, "MQTT publishing failed");

    } else {

        ESP_LOGI(
            TAG,
            "MQTT published: %s",
            payload
        );
    }
}

// ==========================================
// MAIN APPLICATION
// ==========================================

extern "C" void app_main(void)
{
    ESP_LOGI(TAG, "================================");

    ESP_LOGI(TAG, "SMART LABORATORY MONITORING");

    ESP_LOGI(TAG, "GROUP A - NODE 01");

    ESP_LOGI(TAG, "MQ-2 + DHT11 + PASSIVE BUZZER");

    ESP_LOGI(TAG, "================================");

    // Obtain ESP32 MAC address

    ESP_ERROR_CHECK(
        esp_read_mac(
            device_mac,
            ESP_MAC_WIFI_STA
        )
    );

    ESP_LOGI(
        TAG,
        "Device MAC: %02x:%02x:%02x:%02x:%02x:%02x",
        device_mac[0],
        device_mac[1],
        device_mac[2],
        device_mac[3],
        device_mac[4],
        device_mac[5]
    );

    // Configure hardware

    configure_outputs();

    configure_buzzer();

    configure_mq2();

    // Create MQTT event group

    mqtt_event_group = xEventGroupCreate();

    if (mqtt_event_group == NULL) {

        ESP_LOGE(
            TAG,
            "MQTT event group creation failed"
        );

        return;
    }

    // Connect Wi-Fi

    start_wifi();

    ESP_LOGI(TAG, "Monitoring started");

    ESP_LOGI(
        TAG,
        "MQ-2 threshold: %d",
        MQ2_THRESHOLD
    );

    ESP_LOGI(
        TAG,
        "Temperature threshold: %.1f C",
        TEMPERATURE_THRESHOLD
    );

    // Main monitoring loop

    while (true) {

        int gas_value = 0;

        float temperature = 0.0f;

        float humidity = 0.0f;

        // Read MQ-2

        bool mq2_valid = read_mq2(&gas_value);

        // Read DHT11

        bool dht_valid = read_dht11(
            &temperature,
            &humidity
        );

        if (!mq2_valid) {

            ESP_LOGE(
                TAG,
                "MQ-2 reading failed"
            );

            vTaskDelay(
                pdMS_TO_TICKS(MONITOR_INTERVAL_MS)
            );

            continue;
        }

        // Determine alert conditions

        bool smoke_alert =
            gas_value >= MQ2_THRESHOLD;

        bool temperature_alert =
            dht_valid &&
            temperature >= TEMPERATURE_THRESHOLD;

        bool overall_alert =
            smoke_alert || temperature_alert;

        // Print sensor information

        ESP_LOGI(TAG, "--------------------------------");

        ESP_LOGI(
            TAG,
            "MQ-2 Raw Reading: %d / 4095",
            gas_value
        );

        ESP_LOGI(
            TAG,
            "Smoke Status: %s",
            get_smoke_status(gas_value)
        );

        if (dht_valid) {

            ESP_LOGI(
                TAG,
                "DHT11 Temperature: %.1f C",
                temperature
            );

            ESP_LOGI(
                TAG,
                "DHT11 Humidity: %.1f%%",
                humidity
            );

        } else {

            ESP_LOGW(
                TAG,
                "DHT11 reading invalid"
            );
        }

        ESP_LOGI(
            TAG,
            "Temperature Status: %s",
            get_temperature_status(
                temperature,
                dht_valid
            )
        );

        ESP_LOGI(
            TAG,
            "Smoke Alert: %s",
            smoke_alert ? "YES" : "NO"
        );

        ESP_LOGI(
            TAG,
            "Temperature Alert: %s",
            temperature_alert ? "YES" : "NO"
        );

        ESP_LOGI(
            TAG,
            "Overall Status: %s",
            overall_alert ? "WARNING" : "NORMAL"
        );

        // Activate buzzer and LEDs

        update_alerts(overall_alert);

        // Publish MQTT telemetry

        publish_telemetry(
            gas_value,
            dht_valid,
            temperature,
            humidity,
            overall_alert
        );

        // Wait two seconds

        vTaskDelay(
            pdMS_TO_TICKS(MONITOR_INTERVAL_MS)
        );
    }
}
