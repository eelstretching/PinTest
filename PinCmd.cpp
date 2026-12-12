#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "pico/stdlib.h"
#include "pico/status_led.h"


#define LINE_LEN 64

//
// Which pins we've set up as outputs, and whether they're on.
//
static bool pin_ready[NUM_BANK0_GPIOS];
static bool pin_on[NUM_BANK0_GPIOS];


//
// Pins that the board uses for itself (the wireless chip on a W, or the
// onboard LED), which we shouldn't touch.
//
static bool pin_reserved(int pin)
{
#if defined(CYW43_DEFAULT_PIN_WL_REG_ON) && !CYW43_PIN_WL_DYNAMIC
    if(pin == CYW43_DEFAULT_PIN_WL_REG_ON || pin == CYW43_DEFAULT_PIN_WL_DATA_OUT ||
       pin == CYW43_DEFAULT_PIN_WL_DATA_IN || pin == CYW43_DEFAULT_PIN_WL_HOST_WAKE ||
       pin == CYW43_DEFAULT_PIN_WL_CLOCK || pin == CYW43_DEFAULT_PIN_WL_CS) {
        return true;
    }
#endif
#ifdef PICO_DEFAULT_LED_PIN
    if(pin == PICO_DEFAULT_LED_PIN) {
        return true;
    }
#endif
#ifdef PICO_DEFAULT_WS2812_PIN
    if(pin == PICO_DEFAULT_WS2812_PIN) {
        return true;
    }
#endif
    return false;
}

//
// The status LED is on whenever any pin is on.
//
static void update_led()
{
    bool any = false;
    for(int i = 0; i < NUM_BANK0_GPIOS; i++) {
        any = any || pin_on[i];
    }
    status_led_set_state(any);
}

static void set_pin(int pin, bool on)
{
    if(!pin_ready[pin]) {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_OUT);
        pin_ready[pin] = true;
    }
    gpio_put(pin, on);
    pin_on[pin] = on;
    update_led();
    printf("Pin %d %s\n", pin, on ? "ON" : "OFF");
}

static void all_off()
{
    for(int i = 0; i < NUM_BANK0_GPIOS; i++) {
        if(pin_ready[i]) {
            gpio_put(i, 0);
            pin_on[i] = false;
        }
    }
    update_led();
    printf("All pins OFF\n");
}

static void show_status()
{
    int count = 0;
    printf("Pins on:");
    for(int i = 0; i < NUM_BANK0_GPIOS; i++) {
        if(pin_on[i]) {
            printf(" %d", i);
            count++;
        }
    }
    printf(count ? "\n" : " none\n");
}

static void show_help()
{
    printf("\nPinCmd: turn GPIO pins on and off one at a time.\n");
    printf("  n <pin>   turn pin on   (e.g. \"n 7\")\n");
    printf("  o <pin>   turn pin off  (e.g. \"o 7\")\n");
    printf("  a         turn all pins off\n");
    printf("  s         show which pins are on\n");
    printf("  h         show this help\n");
    printf("Usable pins are 0-%d", NUM_BANK0_GPIOS - 1);
    bool first = true;
    for(int i = 0; i < NUM_BANK0_GPIOS; i++) {
        if(pin_reserved(i)) {
            printf("%s%d", first ? ", except " : ", ", i);
            first = false;
        }
    }
    printf(".\n");
}

//
// Parses the pin number following a command, or returns -1 with a
// message if it isn't usable.
//
static int parse_pin(const char *arg)
{
    char *end;
    while(isspace((unsigned char) *arg)) {
        arg++;
    }
    long pin = strtol(arg, &end, 10);
    while(isspace((unsigned char) *end)) {
        end++;
    }
    if(end == arg || *end != '\0') {
        printf("Expected a pin number, e.g. \"n 7\"\n");
        return -1;
    }
    if(pin < 0 || pin >= NUM_BANK0_GPIOS) {
        printf("Pin %ld is out of range (0-%d)\n", pin, NUM_BANK0_GPIOS - 1);
        return -1;
    }
    if(pin_reserved(pin)) {
        printf("Pin %ld is used by the board itself\n", pin);
        return -1;
    }
    return pin;
}

static void run_command(char *line)
{
    while(isspace((unsigned char) *line)) {
        line++;
    }
    if(*line == '\0') {
        return;
    }
    char cmd = tolower((unsigned char) *line);
    int pin;
    switch(cmd) {
        case 'n':
        case 'o':
            pin = parse_pin(line + 1);
            if(pin >= 0) {
                set_pin(pin, cmd == 'n');
            }
            break;
        case 'a':
            all_off();
            break;
        case 's':
            show_status();
            break;
        case 'h':
        case '?':
            show_help();
            break;
        default:
            printf("Unknown command '%c', type h for help\n", *line);
            break;
    }
}

int main()
{
    stdio_init_all();
    status_led_init();

    char line[LINE_LEN];
    int len = 0;
    bool connected = false;
    int prev = 0;

    while(true) {
        //
        // Say hello whenever a terminal connects, so you don't miss it.
        //
        if(stdio_usb_connected() != connected) {
            connected = !connected;
            if(connected) {
                show_help();
                printf("> ");
                len = 0;
            }
        }

        int c = getchar_timeout_us(100000);
        if(c == PICO_ERROR_TIMEOUT) {
            continue;
        }
        //
        // Terminals may end lines with \r, \n, or \r\n; treat \r\n as one.
        //
        bool crlf = (c == '\n' && prev == '\r');
        prev = c;
        if(crlf) {
            continue;
        }
        if(c == '\r' || c == '\n') {
            printf("\n");
            line[len] = '\0';
            run_command(line);
            len = 0;
            printf("> ");
        } else if(c == '\b' || c == 127) {
            if(len > 0) {
                len--;
                printf("\b \b");
            }
        } else if(isprint(c) && len < LINE_LEN - 1) {
            line[len++] = c;
            putchar(c);
        }
    }
}
