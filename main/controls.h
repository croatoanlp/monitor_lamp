#ifndef controls_h
#define controls_h

#include "iot_button.h"
#include "iot_knob.h"
#include "button_gpio.h"
#include "const.h"
#include "leds.h"

typedef enum {
    right = 1,
    left = -1
} knob_direction_t;

typedef enum controlState{
    unoperational = 0,
    adjust_front_brightness = 1,
    adjust_front_hue = 2,
    adjust_front_sat = 3,
    adjust_back_brightness = 4,
    adjust_back_hue = 5,
    adjust_back_sat = 6
} control_state_t;

void configure_controls();

void backlight_button_cb(void* args, void* data);

void frontlight_button_cb(void* args, void* data);

void encoder_button_cb(void* args, void* data);

void rotate_encoder(knob_direction_t direction);

void encoder_cb(void* args, void* data);

/* Cycle throgh control states of controlled LEDs */
void cycle_control_state();

/* Change controlled LED from front- to backlight and vice versa*/
void toggle_control_state();

/* Reset control state to brightness*/
void reset_control_state();

/* Disable control of a turned off LED*/
void clear_control_state();

#endif // controls_h