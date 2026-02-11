#include "leds.h"

void update_led(led_t * led){
    if (!led->state == off) {
        for(int i = 0; i < led->strip_config.max_leds; i++){
            led_strip_set_pixel_hsv(led->led_strip, i, led->hsv.h, led->hsv.s, led->hsv.v);
        }

        led_strip_refresh(led->led_strip);   
        led->state = on; 
    } else {
        // Turn off
        led_strip_clear(led->led_strip);
        led->state = off;
    }
}

void configure_leds(led_t* backlight, led_t* frontlight){    
    // Backlight LED strip
    *backlight = (led_t){
        .strip_config = {
        .strip_gpio_num = BACKLIGHT_GPIO,
        .max_leds = BACKLIGHT_LEDS,
        },
        .rmt_config = {
            .resolution_hz = 10 * 1000 * 1000, // 10MHz
            .flags.with_dma = false,
        },
        .state = off,
        .hsv = DEFAULT_HSV,
    };

    ESP_ERROR_CHECK(led_strip_new_rmt_device(&(backlight->strip_config), &(backlight->rmt_config), &(backlight->led_strip)));

    led_strip_clear(backlight->led_strip);

    // Frontlight LED strip
    *frontlight = (led_t){
        .strip_config = {
        .strip_gpio_num = FRONTLIGHT_GPIO,
        .max_leds = FRONTLIGHT_LEDS,
        },
        .rmt_config = {
            .resolution_hz = 10 * 1000 * 1000, // 10MHz
            .flags.with_dma = false,
        },
        .state = off,
        .hsv = DEFAULT_HSV,
    };

    ESP_ERROR_CHECK(led_strip_new_rmt_device(&(frontlight->strip_config), &(frontlight->rmt_config), &(frontlight->led_strip)));

    led_strip_clear(frontlight->led_strip);

    ESP_LOGI(TAG, "Successfully configured LEDs.");
}

void change_without_overflow(uint8_t* variable, int8_t change){
    if(change > 0) {
        if (*variable <= UINT8_MAX - change){
            *variable += change;
        } else {
            *variable = UINT8_MAX;
        }
    } else {
        if(*variable >= -change){
            *variable += change;
        } else {
            *variable = 0;
        }
    }
}

void change_hue(uint16_t* variable, int8_t change){
    if(change > 0) {
        if (*variable < 360 - change){
            *variable += change;
        } else {
            *variable = ( *variable + change ) % 360;
        }
    } else {
        if(*variable >= -change){
            *variable += change;
        } else {
            *variable = 360 + (*variable + change);
        }
    }
    ESP_LOGI(TAG, "Changed Hue to: %d", (int)*variable);
}