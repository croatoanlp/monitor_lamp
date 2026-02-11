/* Monitor Lamp Software
*/
#include "main.h"

/********************************************************************************
 * MAIN
 */

void app_main(void)
{
    /* Configure the peripherals */
    configure_leds(&backlight, &frontlight);
    configure_controls();

    /* Main loop */

    while (1) {
       vTaskDelay(1000 / portTICK_PERIOD_MS);
       // TODO: sleep until button pressed
    }
}
