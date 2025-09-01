#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>

struct keyboard_state;
typedef void (*key_action_t)(struct keyboard_state* state);

typedef struct {
    char ascii_char;
    char shift_ascii_char;
    key_action_t action;
} key_mapping_t;

typedef struct keyboard_state {
    uint8_t shift_pressed;
    uint8_t ctrl_pressed;
    uint8_t alt_pressed;
    uint8_t caps_lock_on;
} keyboard_state_t;

void keyboard_init();
void handle_keyboard_interrupt();
char kgetc();

#endif // KEYBOARD_H