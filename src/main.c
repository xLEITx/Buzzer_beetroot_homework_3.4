#include <stdio.h>
#include <pitches.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"
#include "esp_err.h"

#define BUZZER_GPIO     4                       // Пін, до якого підключено контакт S (I/O)
#define LEDC_TIMER      LEDC_TIMER_0
#define LEDC_MODE       LEDC_LOW_SPEED_MODE     // ESP32-S3 підтримує тільки LOW_SPEED_MODE
#define LEDC_CHANNEL    LEDC_CHANNEL_0
#define LEDC_DUTY_RES   LEDC_TIMER_10_BIT       // Роздільна здатність 10 біт (0 - 1023)
#define LEDC_DUTY_50    (512)                   // 50% заповнення (максимальна гучність)

void buzzer_init(void) {
    // 1. Налаштування таймера LEDC
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_MODE,
        .duty_resolution  = LEDC_DUTY_RES,
        .timer_num        = LEDC_TIMER,
        .freq_hz          = 1000,               // Початкова частота 1000 Гц
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    // 2. Налаштування каналу LEDC
    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = BUZZER_GPIO,
        .duty           = 0,                    // Початково звук вимкнено
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
}

void buzzer_play_tone(uint32_t freq_hz, uint32_t duty) {
    if (freq_hz == 0 || duty == 0) {
        // Зупинка звуку
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 0));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LEDC_CHANNEL));
    } else {
        // Зміна частоти (висоти тону) та шпаруватості (гучності)
        ESP_ERROR_CHECK(ledc_set_freq(LEDC_MODE, LEDC_TIMER, freq_hz));
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, duty));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LEDC_CHANNEL));
    }
}

void app_main(void) {
    buzzer_init();

    while (1) {
        // Звук 1000 Гц на максимальній гучності (50% duty)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(400));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(100));

        buzzer_play_tone(NOTE_E5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(400));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(100));

        buzzer_play_tone(NOTE_G5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(200));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        buzzer_play_tone(NOTE_G5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(200));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        buzzer_play_tone(NOTE_G5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(200));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        buzzer_play_tone(NOTE_G5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(100));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(25));

        buzzer_play_tone(NOTE_G5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(200));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        buzzer_play_tone(NOTE_G5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(100));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(25));

        buzzer_play_tone(NOTE_G5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(200));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));




        
    }
}
