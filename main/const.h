/* Target: 
* ESP32 Wroom32 on AZ Delivery ESP32 DevkitC V4
* Pinout: https://cdn.shopify.com/s/files/1/1509/1638/files/ESP32_DevKit_C_V4_Pinout.pdf?v=1615364529
*
*/
#ifndef const_h
#define const_h

/* Logging */
extern const char *TAG;

/* General Controls */
#define BUTTON_PRESSED 0
#define BUTTON_UNPRESSED 1
#define BUTTON_LONG_PRESS_MS 500
#define DEFAULT_HSV {.h = 0, .s = 255, .v = 100}
#define CONTROL_MODE_RESET_TIME_MS 3000
#define ENCODER_BRIGHTNESS_STEP_SIZE 10
#define ENCODER_HUE_STEP_SIZE 5
#define ENCODER_SAT_STEP_SIZE 10

/* Backlight LED Array */
static const int BACKLIGHT_GPIO = 14;
static const int BACKLIGHT_LEDS = 32;

/* Backlight Button */
static const int BACKLIGHT_BUTTON_GPIO = 19;
#define BACKLIGHT_BUTTON_EVENT (1UL << 0U)

/* Frontlight LED Array */
static const int FRONTLIGHT_GPIO  = 5;
static const int FRONTLIGHT_LEDS = 52;

/* Frontlight Button */
static const int FRONTLIGHT_BUTTON_GPIO  = 18;

/* Rotary Encoder */
static const int ENCODER_A_GPIO = 32;
static const int ENCODER_B_GPIO = 33;
static const int ENCODER_BUTTON_GPIO = 25;



#endif // const_h
