#include <stdio.h>
#include "pico/stdlib.h"
#include "library.h"

#define LED_PINK 12 // GPIO do led rgb (output)
#define BUTTON_A 5 // GPIO do botão A (input)


int main()
{
    //Inicialmente configurar LED RGB como saída
    gpio_init(LED_PINK); // inicializa
    gpio_set_dir(LED_PINK, GPIO_OUT); // define pino GPIO do LED RGB como de saída
    gpio_put(LED_PINK, false); // define estado lógico de saída de um pino GPIO, inicialmente apagado

    //Configurar botão A como entrada
    gpio_init(BUTTON_A);
    gpio_set_dir(BUTTON_A, GPIO_IN); //definindo como entrada
    gpio_pull_up(BUTTON_A); //garantindo que ele esteja em HIGH quando não estiver pressionado



    while (true) {
        bool button_a_state = gpio_get(BUTTON_A); // pega o estado atual do botão A
        printf("Hello, world!\n");
        sleep_ms(50);
    }
}
