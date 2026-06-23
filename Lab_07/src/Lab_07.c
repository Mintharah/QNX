#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <rpi_gpio.h>

#define LED_PIN     GPIO21
#define BUTTON_PIN  GPIO16
#define DEBOUNCE_MS 50

int main(void)
{
    unsigned prev_level, curr_level, stable_level;
    int led_state = 0;

    printf("[MAIN] PID=%d  TID=%d\n", getpid(), gettid());

    rpi_gpio_setup(LED_PIN,    GPIO_OUT);
    rpi_gpio_setup_pull(BUTTON_PIN, GPIO_IN, GPIO_PUD_UP);

    rpi_gpio_output(LED_PIN, GPIO_LOW);
    rpi_gpio_input(BUTTON_PIN, &stable_level);
    prev_level = stable_level;

    printf("[MAIN] LED pin=%d  BUTTON pin=%d\n", LED_PIN, BUTTON_PIN);
    printf("[MAIN] Press button to toggle LED...\n\n");

    while (1) {
        rpi_gpio_input(BUTTON_PIN, &curr_level);

        if (curr_level != prev_level) {
            delay(DEBOUNCE_MS);
            rpi_gpio_input(BUTTON_PIN, &curr_level);

            if (curr_level != stable_level) {
                stable_level = curr_level;

                if (stable_level == GPIO_LOW) {
                    led_state ^= 1;
                    rpi_gpio_output(LED_PIN, led_state ? GPIO_HIGH : GPIO_LOW);
                    printf("[MAIN] Button pressed -> LED %s\n",
                           led_state ? "ON" : "OFF");
                }
            }
        }

        prev_level = curr_level;
        delay(10);
    }

    rpi_gpio_output(LED_PIN, GPIO_LOW);
    rpi_gpio_cleanup();
    return 0;
}
