#ifndef SCREEN_H
#define SCREEN_H

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h> // Pour va_list dans printk

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    asm volatile ( "inb %1, %0" : "=a"(ret) : "Nd"(port) );
    return ret;
}

static inline void outb(uint16_t port, uint8_t val) {
    asm volatile ( "outb %0, %1" : : "a"(val), "Nd"(port) );
}

typedef enum {
    VGA_COLOR_BLACK = 0, VGA_COLOR_BLUE = 1, VGA_COLOR_GREEN = 2, VGA_COLOR_CYAN = 3,
    VGA_COLOR_RED = 4, VGA_COLOR_MAGENTA = 5, VGA_COLOR_BROWN = 6, VGA_COLOR_LIGHT_GREY = 7,
    VGA_COLOR_DARK_GREY = 8, VGA_COLOR_LIGHT_BLUE = 9, VGA_COLOR_LIGHT_GREEN = 10,
    VGA_COLOR_LIGHT_CYAN = 11, VGA_COLOR_LIGHT_RED = 12, VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_LIGHT_YELLOW = 14, VGA_COLOR_WHITE = 15,
} vga_color_t;

// Fonction pour créer l'attribut de couleur VGA
static inline uint8_t vga_entry_color(vga_color_t fg, vga_color_t bg) {
    return fg | (bg << 4);
}

// Fonctions d'écran
void screen_init();
void clear_screen();
void set_text_color_attr(uint8_t color_attribute); // Pour changer la couleur courante
uint8_t get_text_color_attr(); // Pour obtenir la couleur courante

void print_char_color(char c, uint8_t color_attribute);
void print_string_color(const char* str, uint8_t color_attribute);
void print_dec_color(int n, uint8_t color_attribute);
void print_hex_color(uint32_t n, uint8_t color_attribute);

// Fonctions d'affichage avec la couleur courante (wrappers)
void print_char(char c);
void print_string(const char* str);
void print_dec(int n);
void print_hex(uint32_t n);

// printk simplifié
void printk(const char* format, ...);

// Fonctions du curseur
void enable_cursor(uint8_t cursor_start_scanline, uint8_t cursor_end_scanline);
void disable_cursor();
void update_cursor(int x, int y);

#endif // SCREEN_H