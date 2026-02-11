#ifndef leds_h
#define leds_h

#include "led_strip.h"
#include "esp_log.h"
#include "sdkconfig.h"
#include "const.h"

typedef enum ledState{
    off = 0,
    on = 1,
    disco = 2
} led_state_t;

typedef struct {
    uint16_t h;
    uint8_t s;
    uint8_t v;
} hsv_t;

typedef struct {
    led_strip_handle_t led_strip;
    led_strip_config_t strip_config;
    led_strip_rmt_config_t rmt_config;
    led_state_t state;
    hsv_t hsv;
} led_t;

void update_led(led_t* led);

void configure_leds(led_t* backlight, led_t* frontlight);

void change_without_overflow(uint8_t* variable, int8_t change);

void change_hue(uint16_t* variable, int8_t change);

#endif // leds_h