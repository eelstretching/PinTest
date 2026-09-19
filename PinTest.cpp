#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/clocks.h"


#define START_PIN 2
#define END_PIN 17


int main()
{
    stdio_init_all();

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
        sleep_ms(1000);
        for(int i = START_PIN; i <= END_PIN; i++) {
            gpio_put(i, 0);
        }
        sleep_ms(1000);
    }
}
