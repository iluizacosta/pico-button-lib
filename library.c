
#include "library.h"

#define DEBOUNCE_TIME 50

// Inicialização do botão
void button_init(struct Button *button, uint gpio)
{
    button->gpio = gpio;

    gpio_init(gpio);
    gpio_set_dir(gpio, GPIO_IN);
    gpio_pull_up(gpio);

    // Lê o estado inicial do botão
    bool initial_state = !gpio_get(gpio);

    button->pressed = initial_state;
    button->previous_state = initial_state;

    button->pressed_event = false;
    button->released_event = false;
    button->clicked_event = false;

    button->last_change = to_ms_since_boot(get_absolute_time());
}

// Atualização do estado do botão
void button_update(struct Button *button)
{
    uint32_t current_time = to_ms_since_boot(get_absolute_time());

    // Pull-up: nível baixo (0) significa pressionado
    bool current_state = !gpio_get(button->gpio);

    // Detecta mudança no estado físico
    if (current_state != button->previous_state)
    {
        button->previous_state = current_state;
        button->last_change = current_time;
    }

    // Verifica se o estado permaneceu estável por 50 ms
    if ((current_time - button->last_change) >= DEBOUNCE_TIME)
    {
        // Atualiza somente quando o estado estável for diferente
        if (current_state != button->pressed)
        {
            button->pressed = current_state;

            if (button->pressed)
            {
                button->pressed_event = true;
            }
            else
            {
                button->released_event = true;
                button->clicked_event = true;
            }
        }
    }
}

// Verifica se o botão está pressionado
bool button_is_pressed(struct Button *button)
{
    return button->pressed;
}

// Identifica evento de pressionamento
bool button_was_pressed(struct Button *button)
{
    bool event = button->pressed_event;
    button->pressed_event = false;

    return event;
}

// Identifica evento de soltura
bool button_was_released(struct Button *button)
{
    bool event = button->released_event;
    button->released_event = false;

    return event;
}

// Identifica evento de clique
bool button_was_clicked(struct Button *button)
{
    bool event = button->clicked_event;
    button->clicked_event = false;

    return event;
}
