/**
 * @file library.h
 * @brief Biblioteca de gerenciamento de eventos de botões (com debounce).
 *
 * Fornece uma API para ler botões ligados a GPIOs do Raspberry Pi Pico W
 * (placa BitDogLab), aplicando debounce por software e expondo eventos de
 * pressionamento, soltura e clique.
 *
 * @author Ana Luiza
 * @version 0.1
 */

#ifndef LIBRARY_H
#define LIBRARY_H

#include "pico/stdlib.h"

/**
 * @brief Estado e eventos de um botão.
 *
 * Cada botão físico é representado por uma instância desta estrutura.
 * Ela deve ser inicializada com button_init() e atualizada periodicamente
 * com button_update().
 *
 * @note Os campos são de uso interno da biblioteca. Prefira as funções
 *       button_is_pressed(), button_was_pressed(), button_was_released() e
 *       button_was_clicked() em vez de acessá-los diretamente.
 */
struct Button {
    uint gpio;            /**< Número do GPIO ao qual o botão está ligado. */
    bool pressed;         /**< Estado estável (já com debounce): @c true se pressionado. */
    bool previous_state;  /**< Última leitura bruta do pino, usada para detectar mudanças. */
    bool pressed_event;   /**< Evento pendente de pressionamento (limpo ao ser consultado). */
    bool released_event;  /**< Evento pendente de soltura (limpo ao ser consultado). */
    bool clicked_event;   /**< Evento pendente de clique (limpo ao ser consultado). */
    uint32_t last_change; /**< Instante (ms desde o boot) da última mudança na leitura bruta. */
};

/**
 * @brief Inicializa um botão.
 *
 * Configura o GPIO como entrada com resistor de pull-up interno (o botão é
 * considerado pressionado quando o pino está em nível baixo), lê o estado
 * inicial e zera todos os eventos pendentes.
 *
 * @param[out] button Ponteiro para a estrutura do botão a ser inicializada.
 * @param[in]  gpio   Número do GPIO ao qual o botão está ligado.
 *
 * @pre @p button não pode ser @c NULL.
 */
void button_init(struct Button *button, uint gpio);

/**
 * @brief Atualiza o estado do botão e gera eventos.
 *
 * Lê o pino, aplica debounce e atualiza o estado estável do botão. Um novo
 * estado só é aceito depois de permanecer inalterado por
 * @c DEBOUNCE_TIME (50 ms). Quando o estado estável muda, os eventos
 * correspondentes são marcados como pendentes:
 * - pressionado: @c pressed_event;
 * - solto: @c released_event e @c clicked_event.
 *
 * @param[in,out] button Ponteiro para o botão a ser atualizado.
 *
 * @note Deve ser chamada com frequência (a cada iteração do laço principal)
 *       para que as transições não sejam perdidas.
 */
void button_update(struct Button *button);

/**
 * @brief Informa se o botão está atualmente pressionado.
 *
 * Retorna o estado estável (após debounce). Não consome eventos.
 *
 * @param[in] button Ponteiro para o botão.
 * @return @c true se o botão está pressionado, @c false caso contrário.
 */
bool button_is_pressed(struct Button *button);

/**
 * @brief Verifica se ocorreu um evento de pressionamento.
 *
 * O evento é consumido: após retornar @c true, novas chamadas retornam
 * @c false até que o botão seja pressionado novamente.
 *
 * @param[in,out] button Ponteiro para o botão.
 * @return @c true se o botão foi pressionado desde a última consulta.
 */
bool button_was_pressed(struct Button *button);

/**
 * @brief Verifica se ocorreu um evento de soltura.
 *
 * O evento é consumido: após retornar @c true, novas chamadas retornam
 * @c false até que o botão seja solto novamente.
 *
 * @param[in,out] button Ponteiro para o botão.
 * @return @c true se o botão foi solto desde a última consulta.
 */
bool button_was_released(struct Button *button);

/**
 * @brief Verifica se ocorreu um clique (pressionar e soltar).
 *
 * Um clique é registrado no momento da soltura do botão. O evento é
 * consumido: após retornar @c true, novas chamadas retornam @c false até o
 * próximo clique.
 *
 * @param[in,out] button Ponteiro para o botão.
 * @return @c true se houve um clique desde a última consulta.
 */
bool button_was_clicked(struct Button *button);

#endif /* LIBRARY_H */
