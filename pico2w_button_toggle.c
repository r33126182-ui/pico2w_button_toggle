#include <stdio.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

#define BUTTON_PIN 15
#define DEBOUNCE_MS 50

int main() {
    stdio_init_all();

    if (cyw43_arch_init()) {
        return -1;
    }

    // Startup test: LED must blink 3 times
    for (int i = 0; i < 3; i++) {
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
        sleep_ms(200);
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
        sleep_ms(200);
    }

    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    bool led_state = false;
    bool last_button_state = false;

    while (true) {
        bool current_button_state = !gpio_get(BUTTON_PIN);

        if (current_button_state && !last_button_state) {
            led_state = !led_state;
            cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_state);

            sleep_ms(DEBOUNCE_MS);
        }

        last_button_state = current_button_state;
        sleep_ms(10);
    }
}