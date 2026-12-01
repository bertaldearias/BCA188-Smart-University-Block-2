#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

#include "esp_log.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"
#include "esp_err.h"

#define MQ2_GPIO GPIO_NUM_34
#define DHT22_GPIO GPIO_NUM_4

#define BUZZER_GPIO GPIO_NUM_25
#define RED_LED_GPIO GPIO_NUM_26
#define GREEN_LED_GPIO GPIO_NUM_27

#define MQ2_THRESHOLD 1800
#define TEMPERATURE_THRESHOLD 50.0f

#define MONITOR_INTERVAL_MS 2000

static const char *TAG = "SMART_LAB";

static adc_oneshot_unit_handle_t adc_handle;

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

    while (gpio_get_level(DHT22_GPIO) != level) {
        if ((esp_timer_get_time() - start) > timeout_us) {
            return false;
        }
    }

    return true;
}

static bool read_dht22(float *temperature, float *humidity)
{
    uint8_t data[5] = {};

    gpio_set_direction(DHT22_GPIO, GPIO_MODE_OUTPUT_OD);
    gpio_set_level(DHT22_GPIO, 0);

    vTaskDelay(pdMS_TO_TICKS(2));

    gpio_set_level(DHT22_GPIO, 1);
    esp_rom_delay_us(30);

    gpio_set_direction(DHT22_GPIO, GPIO_MODE_INPUT);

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
        data[0] + data[1] + data[2] + data[3];

    if (checksum != data[4]) {
        return false;
    }

    uint16_t humidity_raw =
        ((uint16_t)data[0] << 8) | data[1];

    uint16_t temperature_raw =
        ((uint16_t)data[2] << 8) | data[3];

    *humidity = humidity_raw / 10.0f;

    if (temperature_raw & 0x8000) {
        *temperature =
            -(temperature_raw & 0x7FFF) / 10.0f;
    } else {
        *temperature = temperature_raw / 10.0f;
    }

    return true;
}

static void update_alerts(bool alert)
{
    gpio_set_level(BUZZER_GPIO, alert ? 1 : 0);
    gpio_set_level(RED_LED_GPIO, alert ? 1 : 0);
    gpio_set_level(GREEN_LED_GPIO, alert ? 0 : 1);
}

extern "C" void app_main(void)
{
    configure_outputs();
    configure_mq2();

    ESP_LOGI(TAG, "Smart Laboratory Monitoring Started");

    vTaskDelay(pdMS_TO_TICKS(2000));

    while (true) {
        int smoke_value = read_mq2();

        float temperature = 0;
        float humidity = 0;

        bool dht_valid =
            read_dht22(&temperature, &humidity);

        bool smoke_alert =
            smoke_value >= MQ2_THRESHOLD;

        bool temperature_alert =
            dht_valid &&
            temperature >= TEMPERATURE_THRESHOLD;

        bool alert =
            smoke_alert || temperature_alert;

        ESP_LOGI(
            TAG,
            "MQ-2 Raw Reading: %d",
            smoke_value
        );

        if (dht_valid) {
            ESP_LOGI(
                TAG,
                "Temperature: %.1f C | Humidity: %.1f%%",
                temperature,
                humidity
            );
        } else {
            ESP_LOGW(TAG, "DHT22 reading failed");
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

        vTaskDelay(
            pdMS_TO_TICKS(MONITOR_INTERVAL_MS)
        );
    }
}
