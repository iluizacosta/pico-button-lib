#ifndef LIBRARY_H
#define LIBRARY_H

#include "pico/stdlib.h"

struct Button {
    uint gpio;
    bool pressed;
    bool previous_state;
    bool pressed_event;
    bool released_event;
    bool clicked_event;
    uint32_t last_change;
};

// inicialização
void button_init(struct Button *button, uint gpio);

// atualização
void button_update(struct Button *button);

//verificação de estado
bool button_is_pressed(struct Button *button);

// identificação de eventos
bool button_was_pressed(struct Button *button);
bool button_was_released(struct Button *button);
bool button_was_clicked(struct Button *button);

#endif
