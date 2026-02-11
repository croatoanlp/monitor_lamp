// INCLUDES
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "esp_log.h"
#include "iot_knob.h"
#include "const.h"
#include "controls.h"
#include "leds.h"


// GLOBAL VARIABLES
led_t backlight;
led_t frontlight;

// Global logging variable
const char *TAG = "monitor_lamp";


