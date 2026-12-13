
#include <stdio.h>
#include "pico/stdlib.h"
#include "library.h"

#define LED_RED 13
#define LED_GREEN 11
#define LED_BLUE 12

#define BUTTON_A 5
#define BUTTON_B 6

// Configura as saídas do LED RGB
void led_init()
{
    gpio_init(LED_RED);
    gpio_set_dir(LED_RED, GPIO_OUT);

    gpio_init(LED_GREEN);
    gpio_set_dir(LED_GREEN, GPIO_OUT);

    gpio_init(LED_BLUE);
    gpio_set_dir(LED_BLUE, GPIO_OUT);

    // Todos os canais desligados
    gpio_put(LED_RED, 0);
    gpio_put(LED_GREEN, 0);
    gpio_put(LED_BLUE, 0);
}

// Controla as cores do LED
void led_color(bool red, bool green, bool blue)
{
    gpio_put(LED_RED, red);
    gpio_put(LED_GREEN, green);
    gpio_put(LED_BLUE, blue);
}

int main()
{
    stdio_init_all();

    struct Button button_a;
    struct Button button_b;

    led_init();

    button_init(&button_a, BUTTON_A);
    button_init(&button_b, BUTTON_B);

    while (true)
    {
        // Atualiza os dois botões
        button_update(&button_a);
        button_update(&button_b);

        // Eventos do botão A
        if (button_was_pressed(&button_a))
        {
            printf("Botao A pressionado!\n");
        }

        if (button_was_released(&button_a))
        {
            printf("Botao A solto!\n");
        }

        if (button_was_clicked(&button_a))
        {
            printf("Clique no botao A!\n");
        }

        // Eventos do botão B
        if (button_was_pressed(&button_b))
        {
            printf("Botao B pressionado!\n");
        }

        if (button_was_released(&button_b))
        {
            printf("Botao B solto!\n");
        }

        if (button_was_clicked(&button_b))
        {
            printf("Clique no botao B!\n");
        }

        // Controla o LED conforme o estado dos botões
        bool a = button_is_pressed(&button_a);
        bool b = button_is_pressed(&button_b);

        if (a && !b)
        {
            led_color(true, false, true); // Rosa
        }
        else if (b && !a)
        {
            led_color(false, false, true); // Azul
        }
        else
        {
            led_color(false, false, false); // Apagado
        }

        sleep_ms(5);
    }

    return 0;
}
