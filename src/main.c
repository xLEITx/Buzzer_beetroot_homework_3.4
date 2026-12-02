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
        // --- 1. Never gonna give you up ---
        // Ne- (A4)
        buzzer_play_tone(NOTE_A4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -ver (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // gon- (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -na (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // give (F#5)
        buzzer_play_tone(NOTE_FS5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(320));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        // you (F#5)
        buzzer_play_tone(NOTE_FS5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(320));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        // up (E5)
        buzzer_play_tone(NOTE_E5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(550));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(120));

        // --- 2. Never gonna let you down ---
        // Ne- (A4)
        buzzer_play_tone(NOTE_A4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -ver (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // gon- (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -na (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // let (E5)
        buzzer_play_tone(NOTE_E5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(320));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        // you (E5)
        buzzer_play_tone(NOTE_E5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(320));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        // down (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(320));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(40));

        // (перехід C#5 -> B4)
        buzzer_play_tone(NOTE_CS5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(220));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(100));

        // --- 3. Never gonna run around and desert you ---
        // Ne- (A4)
        buzzer_play_tone(NOTE_A4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -ver (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // gon- (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -na (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // run (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(420));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        // a- (E5)
        buzzer_play_tone(NOTE_E5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(220));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(30));

        // -round (C#5)
        buzzer_play_tone(NOTE_CS5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(320));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(40));

        // and (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // de- (A4)
        buzzer_play_tone(NOTE_A4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(220));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(40));

        // -sert (A4)
        buzzer_play_tone(NOTE_A4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(220));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(40));

        // you (E5)
        buzzer_play_tone(NOTE_E5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(420));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        // (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(550));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(150));

        // --- 4. Never gonna make you cry ---
        // Ne- (A4)
        buzzer_play_tone(NOTE_A4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -ver (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // gon- (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -na (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // make (F#5)
        buzzer_play_tone(NOTE_FS5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(320));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        // you (F#5)
        buzzer_play_tone(NOTE_FS5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(320));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        // cry (E5)
        buzzer_play_tone(NOTE_E5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(550));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(120));

        // --- 5. Never gonna say goodbye ---
        // Ne- (A4)
        buzzer_play_tone(NOTE_A4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -ver (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // gon- (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -na (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // say (A5)
        buzzer_play_tone(NOTE_A5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(420));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        // good- (C#5)
        buzzer_play_tone(NOTE_CS5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(220));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(30));

        // -bye (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(320));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(40));

        // (перехід C#5 -> B4)
        buzzer_play_tone(NOTE_CS5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(220));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(100));

        // --- 6. Never gonna tell a lie and hurt you ---
        // Ne- (A4)
        buzzer_play_tone(NOTE_A4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -ver (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // gon- (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // -na (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));

        // tell (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(420));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));

        // a (E5)
        buzzer_play_tone(NOTE_E5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(220));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(30));

        // lie (C#5)
        buzzer_play_tone(NOTE_CS5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(320));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(40));
        // and (B4)
        buzzer_play_tone(NOTE_B4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(110));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(20));
        // hurt (A4)
        buzzer_play_tone(NOTE_A4, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(320));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(40));
        // you (E5)
        buzzer_play_tone(NOTE_E5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(420));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(50));
        // (D5)
        buzzer_play_tone(NOTE_D5, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(600));
        buzzer_play_tone(0, LEDC_DUTY_50);
        vTaskDelay(pdMS_TO_TICKS(200));







        
    }
}
