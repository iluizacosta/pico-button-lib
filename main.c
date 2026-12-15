/**
 * @file main.c
 * @brief Programa de demonstração da biblioteca de botões.
 *
 * Lê os botões A e B da BitDogLab, imprime os eventos pela saída serial
 * (USB) e controla a cor do LED RGB de acordo com o estado dos botões.
 */

#include <stdio.h>
#include "pico/stdlib.h"
#include "library.h"

/** @name Pinos do LED RGB
 *  @{ */
#define LED_RED 13   /**< GPIO do canal vermelho do LED RGB. */
#define LED_GREEN 11 /**< GPIO do canal verde do LED RGB. */
#define LED_BLUE 12  /**< GPIO do canal azul do LED RGB. */
/** @} */

/** @name Pinos dos botões
 *  @{ */
#define BUTTON_A 5 /**< GPIO do botão A. */
#define BUTTON_B 6 /**< GPIO do botão B. */
/** @} */

/**
 * @brief Configura os pinos do LED RGB como saída e os mantém apagados.
 */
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

/**
 * @brief Define a cor do LED RGB ligando ou desligando cada canal.
 *
 * @param[in] red   @c true para acender o canal vermelho.
 * @param[in] green @c true para acender o canal verde.
 * @param[in] blue  @c true para acender o canal azul.
 */
void led_color(bool red, bool green, bool blue)
{
    gpio_put(LED_RED, red);
    gpio_put(LED_GREEN, green);
    gpio_put(LED_BLUE, blue);
}

/**
 * @brief Ponto de entrada do programa.
 *
 * Inicializa a saída serial, o LED e os botões A e B. No laço principal:
 * -# atualiza o estado dos botões;
 * -# imprime no terminal os eventos de pressionar, soltar e clicar;
 * -# ajusta o LED: rosa com apenas A pressionado, azul com apenas B
 *    pressionado e apagado nos demais casos.
 *
 * @return Nunca retorna (laço infinito).
 */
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

        // eventos do botão B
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
