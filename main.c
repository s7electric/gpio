#define GPIO_IMPLEMENTATION
#include "gpio.h"


int main() {
    volatile uint32_t* gpio = init();

    set_output(gpio, 26);
    set_high(gpio, 26);
    sleep(2);
    set_low(gpio, 26);
    sleep(2);
    set_high(gpio, 26);
    sleep(2);
    set_low(gpio, 26);
    sleep(2);
    set_high(gpio, 26);
    sleep(2);
    set_low(gpio, 26);
    set_input(gpio,26);
    return 0;
}