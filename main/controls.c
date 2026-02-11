#include "controls.h"

static control_state_t control_state;
static TickType_t last_control_state_change;
extern led_t backlight;
extern led_t frontlight;

void configure_controls(){
    // set default control state
    control_state = unoperational;

    // Backlight Button
    button_handle_t backlight_button;
    const button_config_t backlight_button_config = {0};
    const button_gpio_config_t backlight_button_gpio_config = {
        .gpio_num = BACKLIGHT_BUTTON_GPIO,
        .active_level = BUTTON_PRESSED,
        .enable_power_save = true,
    };
    iot_button_new_gpio_device(&backlight_button_config, &backlight_button_gpio_config, &backlight_button);

    button_event_args_t backlight_button_args = {
    .long_press.press_time = (uint16_t)BUTTON_LONG_PRESS_MS,
    };

    iot_button_register_cb(backlight_button, BUTTON_SINGLE_CLICK, NULL, backlight_button_cb, NULL);
    iot_button_register_cb(backlight_button, BUTTON_LONG_PRESS_START, &backlight_button_args, backlight_button_cb, NULL);

    // Frontlight Button
    button_handle_t frontlight_button;
    const button_config_t frontlight_button_config = {0};
    const button_gpio_config_t frontlight_button_gpio_config = {
        .gpio_num = FRONTLIGHT_BUTTON_GPIO,
        .active_level = BUTTON_PRESSED,
        .enable_power_save = true,
    };
    iot_button_new_gpio_device(&frontlight_button_config, &frontlight_button_gpio_config, &frontlight_button);

    iot_button_register_cb(frontlight_button, BUTTON_SINGLE_CLICK, NULL, frontlight_button_cb, NULL);

    // Knob
    knob_handle_t encoder;
    const knob_config_t encoder_config = {
        .default_direction = 0,
        .gpio_encoder_a = ENCODER_A_GPIO,
        .gpio_encoder_b = ENCODER_B_GPIO,
    };
    encoder = iot_knob_create(&encoder_config);

    iot_knob_register_cb(encoder, KNOB_LEFT, encoder_cb, NULL);
    iot_knob_register_cb(encoder, KNOB_RIGHT, encoder_cb, NULL);

    // Knob Button
    button_handle_t encoder_button;
    const button_config_t knob_button_config = {0};
    const button_gpio_config_t knob_button_gpio_config = {
        .gpio_num = ENCODER_BUTTON_GPIO,
        .active_level = BUTTON_PRESSED,
        .enable_power_save = true,
    };
    iot_button_new_gpio_device(&knob_button_config, &knob_button_gpio_config, &encoder_button);

    iot_button_register_cb(encoder_button, BUTTON_SINGLE_CLICK, NULL, encoder_button_cb, NULL);

    ESP_LOGI(TAG, "Successfully configured controls.");
}


void backlight_button_cb(void* args, void* data){
    button_event_t event = iot_button_get_event(args);
    switch(event){
        case BUTTON_SINGLE_CLICK: 
            ESP_LOGI(TAG, "Backlight Short Click!");
            if (backlight.state == off) {
                // Turn on  
                backlight.state = on; 
                control_state = adjust_back_brightness;
            } else {
                // Turn off
                backlight.state = off;
                clear_control_state();
            }
            update_led(&backlight);
            last_control_state_change = xTaskGetTickCount();
            break;
        case BUTTON_LONG_PRESS_START:
            ESP_LOGI(TAG, "Backlight Long Press!");
            //todo: enable/disable disco mode
            // backlight_led.state = disco;
            break;
        default:
            break;
    }    
};

void frontlight_button_cb(void* args, void* data){
    ESP_LOGI(TAG, "Frontlight Short Click!");
    if(frontlight.state == off){
        frontlight.state = on;
        control_state = adjust_front_brightness;
    } else {
        frontlight.state = off;
        clear_control_state();
    }
    update_led(&frontlight);
    last_control_state_change = xTaskGetTickCount();
}

void rotate_encoder(knob_direction_t direction){
    int8_t step = 0;

    switch(control_state){
        case unoperational:
            break;
        case adjust_back_brightness:
            step = ENCODER_BRIGHTNESS_STEP_SIZE * (int8_t) direction;
            change_without_overflow(&(backlight.hsv.v), step);
            update_led(&backlight);
            break;
        case adjust_back_hue:
            step = ENCODER_HUE_STEP_SIZE * (int8_t) direction;
            change_hue(&(backlight.hsv.h), step);
            update_led(&backlight);
            break;
        case adjust_back_sat:
            step = ENCODER_SAT_STEP_SIZE * (int8_t) direction;
            change_without_overflow(&(backlight.hsv.s), step);
            update_led(&backlight);
            break;
        case adjust_front_brightness:
            step = ENCODER_BRIGHTNESS_STEP_SIZE * (int8_t) direction;
            change_without_overflow(&(frontlight.hsv.v), step);
            update_led(&frontlight);
            break;
        case adjust_front_hue:
            step = ENCODER_HUE_STEP_SIZE * (int8_t) direction;
            change_hue(&(frontlight.hsv.h), step);
            update_led(&frontlight);
            break;
        case adjust_front_sat:
            step = ENCODER_SAT_STEP_SIZE * (int8_t) direction;
            change_without_overflow(&(frontlight.hsv.s), step);
            update_led(&frontlight);
            break;
    }
}

void encoder_cb(void* args, void* data){
    knob_event_t event = iot_knob_get_event(args);
    if((xTaskGetTickCount() - last_control_state_change) > pdMS_TO_TICKS(CONTROL_MODE_RESET_TIME_MS)){
        // Timeout; reset control state to brightness
        reset_control_state();
        ESP_LOGI(TAG, "Reset control state.");
    }
    ESP_LOGI(TAG, "Encoder rotated! Event: %d", (int)event);

    switch(event){
        case KNOB_LEFT:
            ESP_LOGI(TAG, "Encoder left!");
            rotate_encoder(left);
            break;
        case KNOB_RIGHT:
            ESP_LOGI(TAG, "Encoder right!");
            rotate_encoder(right);
            break;
        default:
            break;
    }

    last_control_state_change = xTaskGetTickCount();
}

void encoder_button_cb(void* args, void* data){
    ESP_LOGI(TAG, "Encoder Click!");
    cycle_control_state();
    last_control_state_change = xTaskGetTickCount();
    ESP_LOGI(TAG, "Switched Control State to %d", control_state);
}

void cycle_control_state(){
    switch(control_state){
        case unoperational:
            break;
        case adjust_back_brightness:
            control_state = adjust_back_hue;
            break;
        case adjust_back_hue:
            control_state = adjust_back_sat;
            break;
        case adjust_back_sat:
            control_state = adjust_back_brightness;
            break;
        case adjust_front_brightness:
            control_state = adjust_front_hue;
            break;
        case adjust_front_hue:
            control_state = adjust_front_sat;
            break;
        case adjust_front_sat:
            control_state = adjust_front_brightness;
            break;
    }
}

void toggle_control_state(){
    switch(control_state){
        case unoperational:
            break;
        case adjust_back_brightness:
        case adjust_back_hue:
        case adjust_back_sat:
            control_state = adjust_front_brightness;
            break;
        case adjust_front_brightness:
        case adjust_front_hue:
        case adjust_front_sat:
            control_state = adjust_back_brightness;
            break;
    }
}

void reset_control_state(){
    switch(control_state){
        case unoperational:
            break;
        case adjust_back_brightness:
        case adjust_back_hue:
        case adjust_back_sat:
            control_state = adjust_back_brightness;
            break;
        case adjust_front_brightness:
        case adjust_front_hue:
        case adjust_front_sat:
            control_state = adjust_front_brightness;
            break;
    }
}

void clear_control_state(){
    switch(control_state){
        case unoperational:
            break;
        case adjust_back_brightness:
        case adjust_back_hue:
        case adjust_back_sat:
            if(backlight.state == off){
                if(frontlight.state == off){
                    control_state = unoperational;
                } else {
                    control_state = adjust_front_brightness;
                }
            }
            break;
        case adjust_front_brightness:
        case adjust_front_hue:
        case adjust_front_sat:
            if(frontlight.state == off){
                if(backlight.state == off){
                    control_state = unoperational;
                } else {
                    control_state = adjust_back_brightness;
                }
            }
            break;
    }
}
