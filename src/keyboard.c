#include <keyboard.h>
#include <screen.h>
#include <stdint.h>

static keyboard_state_t kbd_state;
static void handle_backspace(keyboard_state_t* state);

static const key_mapping_t scancode_map[128] = {
    [0x01] = { .ascii_char = 27,   .shift_ascii_char = 27,    .action = NULL },
    [0x02] = { .ascii_char = '1',  .shift_ascii_char = '!',    .action = NULL },
    [0x03] = { .ascii_char = '2',  .shift_ascii_char = '@',    .action = NULL },
    [0x04] = { .ascii_char = '3',  .shift_ascii_char = '#',    .action = NULL },
    [0x05] = { .ascii_char = '4',  .shift_ascii_char = '$',    .action = NULL },
    [0x06] = { .ascii_char = '5',  .shift_ascii_char = '%',    .action = NULL },
    [0x07] = { .ascii_char = '6',  .shift_ascii_char = '^',    .action = NULL },
    [0x08] = { .ascii_char = '7',  .shift_ascii_char = '&',    .action = NULL },
    [0x09] = { .ascii_char = '8',  .shift_ascii_char = '*',    .action = NULL },
    [0x0A] = { .ascii_char = '9',  .shift_ascii_char = '(',    .action = NULL },
    [0x0B] = { .ascii_char = '0',  .shift_ascii_char = ')',    .action = NULL },
    [0x0C] = { .ascii_char = '-',  .shift_ascii_char = '_',    .action = NULL },
    [0x0D] = { .ascii_char = '=',  .shift_ascii_char = '+',    .action = NULL },
    [0x0E] = { .ascii_char = '\b', .shift_ascii_char = '\b',   .action = handle_backspace },
    [0x0F] = { .ascii_char = '\t', .shift_ascii_char = '\t',   .action = NULL },
    [0x10] = { .ascii_char = 'q',  .shift_ascii_char = 'Q',    .action = NULL },
    [0x11] = { .ascii_char = 'w',  .shift_ascii_char = 'W',    .action = NULL },
    [0x12] = { .ascii_char = 'e',  .shift_ascii_char = 'E',    .action = NULL },
    [0x13] = { .ascii_char = 'r',  .shift_ascii_char = 'R',    .action = NULL },
    [0x14] = { .ascii_char = 't',  .shift_ascii_char = 'T',    .action = NULL },
    [0x15] = { .ascii_char = 'y',  .shift_ascii_char = 'Y',    .action = NULL },
    [0x16] = { .ascii_char = 'u',  .shift_ascii_char = 'U',    .action = NULL },
    [0x17] = { .ascii_char = 'i',  .shift_ascii_char = 'I',    .action = NULL },
    [0x18] = { .ascii_char = 'o',  .shift_ascii_char = 'O',    .action = NULL },
    [0x19] = { .ascii_char = 'p',  .shift_ascii_char = 'P',    .action = NULL },
    [0x1A] = { .ascii_char = '[',  .shift_ascii_char = '{',    .action = NULL },
    [0x1B] = { .ascii_char = ']',  .shift_ascii_char = '}',    .action = NULL },
    [0x1C] = { .ascii_char = '\n', .shift_ascii_char = '\n',   .action = NULL },
    [0x1E] = { .ascii_char = 'a',  .shift_ascii_char = 'A',    .action = NULL },
    [0x1F] = { .ascii_char = 's',  .shift_ascii_char = 'S',    .action = NULL },
    [0x20] = { .ascii_char = 'd',  .shift_ascii_char = 'D',    .action = NULL },
    [0x21] = { .ascii_char = 'f',  .shift_ascii_char = 'F',    .action = NULL },
    [0x22] = { .ascii_char = 'g',  .shift_ascii_char = 'G',    .action = NULL },
    [0x23] = { .ascii_char = 'h',  .shift_ascii_char = 'H',    .action = NULL },
    [0x24] = { .ascii_char = 'j',  .shift_ascii_char = 'J',    .action = NULL },
    [0x25] = { .ascii_char = 'k',  .shift_ascii_char = 'K',    .action = NULL },
    [0x26] = { .ascii_char = 'l',  .shift_ascii_char = 'L',    .action = NULL },
    [0x27] = { .ascii_char = ';',  .shift_ascii_char = ':',    .action = NULL },
    [0x28] = { .ascii_char = '\'', .shift_ascii_char = '"',    .action = NULL },
    [0x29] = { .ascii_char = '`',  .shift_ascii_char = '~',    .action = NULL },
    [0x2B] = { .ascii_char = '\\', .shift_ascii_char = '|',    .action = NULL },
    [0x2C] = { .ascii_char = 'z',  .shift_ascii_char = 'Z',    .action = NULL },
    [0x2D] = { .ascii_char = 'x',  .shift_ascii_char = 'X',    .action = NULL },
    [0x2E] = { .ascii_char = 'c',  .shift_ascii_char = 'C',    .action = NULL },
    [0x2F] = { .ascii_char = 'v',  .shift_ascii_char = 'V',    .action = NULL },
    [0x30] = { .ascii_char = 'b',  .shift_ascii_char = 'B',    .action = NULL },
    [0x31] = { .ascii_char = 'n',  .shift_ascii_char = 'N',    .action = NULL },
    [0x32] = { .ascii_char = 'm',  .shift_ascii_char = 'M',    .action = NULL },
    [0x33] = { .ascii_char = ',',  .shift_ascii_char = '<',    .action = NULL },
    [0x34] = { .ascii_char = '.',  .shift_ascii_char = '>',    .action = NULL },
    [0x35] = { .ascii_char = '/',  .shift_ascii_char = '?',    .action = NULL },
    [0x39] = { .ascii_char = ' ',  .shift_ascii_char = ' ',    .action = NULL },
};

static void handle_backspace(keyboard_state_t* state) {
    (void)state;
    print_char('\b');
}

void keyboard_init() {
    kbd_state.shift_pressed = 0;
    kbd_state.ctrl_pressed = 0;
    kbd_state.alt_pressed = 0;
    kbd_state.caps_lock_on = 0;
}

static uint8_t read_scancode(void) {
    while ((inb(0x64) & 0x01) == 0) {
        asm volatile("pause");
    }
    return inb(0x60);
}

void handle_keyboard_interrupt() {
    uint8_t scancode = read_scancode();
    switch (scancode) {
        case 0x2A: case 0x36: kbd_state.shift_pressed = 1; return;
        case 0xAA: case 0xB6: kbd_state.shift_pressed = 0; return;
    }
    if (scancode >= 0x80) return;
    key_mapping_t mapping = scancode_map[scancode];
    if (mapping.action) {
        mapping.action(&kbd_state);
        return;
    }
    char char_to_print = kbd_state.shift_pressed ? mapping.shift_ascii_char : mapping.ascii_char;
    if (char_to_print) {
        print_char(char_to_print);
    }
}

char kgetc() {
    char char_to_return = 0;
    while (char_to_return == 0) {
        uint8_t scancode = read_scancode();
        switch (scancode) {
            case 0x2A: case 0x36: kbd_state.shift_pressed = 1; continue;
            case 0xAA: case 0xB6: kbd_state.shift_pressed = 0; continue;
        }
        if (scancode >= 0x80) continue;
        key_mapping_t mapping = scancode_map[scancode];
        char_to_return = kbd_state.shift_pressed ? mapping.shift_ascii_char : mapping.ascii_char;
    }
    return char_to_return;
}