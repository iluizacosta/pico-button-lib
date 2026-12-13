#include <stdio.h>
#include "pico/stdlib.h"
#include "library.h"

#define LED_RED 13
#define LED_GREEN 11
#define LED_BLUE 12
#define BUTTON_A 5

int main()
{
    // Inicializar os três pinos
    gpio_init(LED_RED);
    gpio_set_dir(LED_RED, GPIO_OUT);

    gpio_init(LED_GREEN);
    gpio_set_dir(LED_GREEN, GPIO_OUT);

    gpio_init(LED_BLUE);
    gpio_set_dir(LED_BLUE, GPIO_OUT); // define estado lógico de saída de um pino GPIO, inicialmente apagado

    gpio_put(LED_RED, true);
    gpio_put(LED_GREEN, false);
    gpio_put(LED_BLUE, true);

    gpio_init(BUTTON_A);
    gpio_set_dir(BUTTON_A, GPIO_IN);
    gpio_pull_up(BUTTON_A);

    while (true)
    {
        bool button_a_state = gpio_get(BUTTON_A); // pega o estado atual do botão A
        if (button_a_state == false)
        {
            gpio_put(LED_RED, true);
            gpio_put(LED_BLUE, true); // LED aceso
        }
        else
        {
            gpio_put(LED_RED, false);
            gpio_put(LED_BLUE, false); // LED apagado
        }
        sleep_ms(50);
    }
}
