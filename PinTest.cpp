#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/clocks.h"
#include "pico/status_led.h"


#define START_PIN 2
#define END_PIN 17


int main()
{
    stdio_init_all();
    status_led_init();

    //
    // Turn on pins for a second, then turn them off.
    //
    for(int i = START_PIN; i <= END_PIN; i++) {
        gpio_init(i);
        gpio_set_dir(i, GPIO_OUT);
    }
    while(true) {
        for(int i = START_PIN; i <= END_PIN; i++) {
            gpio_put(i, 1);
        }
        status_led_set_state(true);
        sleep_ms(1000);
        for(int i = START_PIN; i <= END_PIN; i++) {
            gpio_put(i, 0);
        }
        status_led_set_state(false);
        sleep_ms(1000);
    }
}
