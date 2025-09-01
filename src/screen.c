#include <screen.h>

volatile uint16_t* const VIDEO_MEMORY = (uint16_t*)0xB8000;
const size_t SCREEN_WIDTH = 80;
const size_t SCREEN_HEIGHT = 25;

size_t cursor_x = 0;
size_t cursor_y = 0;
uint8_t current_color_attribute; // Sera initialisée dans screen_init

// Ports pour le contrôleur VGA (CRT Controller)
#define VGA_CTRL_REGISTER 0x3D4
#define VGA_DATA_REGISTER 0x3D5

// --- Fonctions du curseur ---
void enable_cursor(uint8_t cursor_start_scanline, uint8_t cursor_end_scanline) {
    outb(VGA_CTRL_REGISTER, 0x0A);
    outb(VGA_DATA_REGISTER, (inb(VGA_DATA_REGISTER) & 0xC0) | cursor_start_scanline);
    outb(VGA_CTRL_REGISTER, 0x0B);
    outb(VGA_DATA_REGISTER, (inb(VGA_DATA_REGISTER) & 0xE0) | cursor_end_scanline);
}

void disable_cursor() {
    outb(VGA_CTRL_REGISTER, 0x0A);
    outb(VGA_DATA_REGISTER, 0x20);
}

void update_cursor(int x, int y) {
    uint16_t pos = y * SCREEN_WIDTH + x;
    outb(VGA_CTRL_REGISTER, 0x0F);
    outb(VGA_DATA_REGISTER, (uint8_t)(pos & 0xFF));
    outb(VGA_CTRL_REGISTER, 0x0E);
    outb(VGA_DATA_REGISTER, (uint8_t)((pos >> 8) & 0xFF));
}

// --- Fonctions d'affichage ---
static inline uint16_t vga_entry_char_attr(char c, uint8_t color_attr) {
    return (uint16_t)c | ((uint16_t)color_attr << 8);
}

static void put_char_at(char c, uint8_t color_attr, size_t x, size_t y) {
    const size_t index = y * SCREEN_WIDTH + x;
    VIDEO_MEMORY[index] = vga_entry_char_attr(c, color_attr);
}

void set_text_color_attr(uint8_t color_attribute) {
    current_color_attribute = color_attribute;
}

uint8_t get_text_color_attr() {
    return current_color_attribute;
}

static void scroll_screen() {
    for (size_t y = 0; y < SCREEN_HEIGHT - 1; ++y) {
        for (size_t x = 0; x < SCREEN_WIDTH; ++x) {
            VIDEO_MEMORY[y * SCREEN_WIDTH + x] = VIDEO_MEMORY[(y + 1) * SCREEN_WIDTH + x];
        }
    }
    for (size_t x = 0; x < SCREEN_WIDTH; ++x) {
        put_char_at(' ', current_color_attribute, x, SCREEN_HEIGHT - 1);
    }
    cursor_y = SCREEN_HEIGHT - 1;
    // cursor_x est déjà géré par l'appelant ou reste où il était
}

void clear_screen() {
    cursor_x = 0;
    cursor_y = 0;
    for (size_t y = 0; y < SCREEN_HEIGHT; ++y) {
        for (size_t x = 0; x < SCREEN_WIDTH; ++x) {
            put_char_at(' ', current_color_attribute, x, y);
        }
    }
    update_cursor(cursor_x, cursor_y);
}

void print_char_color(char c, uint8_t color_attribute) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\t') { // Gérer la tabulation (simple : avance de 4 espaces, sans alignement sur colonnes)
        for(int i = 0; i < 4 - (int)(cursor_x % 4); i++)
             print_char_color(' ', color_attribute); // Récursif mais simple
    } else if (c >= ' ') { // Caractères imprimables
        put_char_at(c, color_attribute, cursor_x, cursor_y);
        cursor_x++;
    } else if (c == '\b') { // Gérer Backspace
        if (cursor_x > 0) {
            cursor_x--;
            put_char_at(' ', color_attribute, cursor_x, cursor_y); // Efface avec un espace
            // update_cursor est déjà appelé à la fin de print_char_color
        }
    }

    if (cursor_x >= SCREEN_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }
    if (cursor_y >= SCREEN_HEIGHT) {
        scroll_screen();
        // cursor_x est déjà à 0 si on vient d'un dépassement de ligne,
        // ou il reste à sa valeur si on a scrollé suite à un \n en dernière ligne.
        // On le remet à 0 si un scroll a eu lieu à cause d'un print normal.
        // Pour simplifier : cursor_x = 0; après scroll si la logique de print_char le cause.
        // La logique de scroll_screen met déjà cursor_y à SCREEN_HEIGHT - 1
    }
    update_cursor(cursor_x, cursor_y);
}

void print_char(char c) {
    print_char_color(c, current_color_attribute);
}

void print_string_color(const char* str, uint8_t color_attribute) {
    for (size_t i = 0; str[i] != '\0'; ++i) {
        print_char_color(str[i], color_attribute);
    }
}

void print_string(const char* str) {
    print_string_color(str, current_color_attribute);
}

void print_dec_color(int n, uint8_t color_attribute) {
    if (n == 0) {
        print_char_color('0', color_attribute);
        return;
    }
    char buffer[12]; // Pour int 32 bits + signe + '\0'
    int i = 0;
    uint8_t is_negative = 0;

    if (n < 0) {
        is_negative = 1;
        n = -n;
    }

    // Convertit le nombre en chaîne inversée
    do {
        buffer[i++] = (n % 10) + '0';
        n /= 10;
    } while (n > 0);

    if (is_negative) {
        buffer[i++] = '-';
    }
    buffer[i] = '\0';

    // Inverse la chaîne pour l'afficher correctement
    for (int j = 0, k = i - 1; j < k; ++j, --k) {
        char temp = buffer[j];
        buffer[j] = buffer[k];
        buffer[k] = temp;
    }
    print_string_color(buffer, color_attribute);
}

void print_dec(int n) {
    print_dec_color(n, current_color_attribute);
}

void print_hex_color(uint32_t n, uint8_t color_attribute) {
    print_string_color("0x", color_attribute);
    if (n == 0) {
        print_char_color('0', color_attribute);
        return;
    }
    char buffer[9]; // 8 chiffres hexa + '\0'
    int i = 0;
    do {
        uint8_t digit = n % 16;
        if (digit < 10) {
            buffer[i++] = digit + '0';
        } else {
            buffer[i++] = (digit - 10) + 'A';
        }
        n /= 16;
    } while (n > 0);
    buffer[i] = '\0';

    // Inverse la chaîne
    for (int j = 0, k = i - 1; j < k; ++j, --k) {
        char temp = buffer[j];
        buffer[j] = buffer[k];
        buffer[k] = temp;
    }
    print_string_color(buffer, color_attribute);
}

void print_hex(uint32_t n) {
    print_hex_color(n, current_color_attribute);
}

void printk(const char* format, ...) {
    va_list args;
    va_start(args, format);
    uint8_t original_color = get_text_color_attr(); // Sauvegarde la couleur pour la restaurer

    for (int i = 0; format[i] != '\0'; ++i) {
        if (format[i] == '%') {
            i++;
            switch (format[i]) {
                case 's': print_string_color(va_arg(args, const char*), original_color); break;
                case 'd': print_dec_color(va_arg(args, int), original_color); break;
                case 'x': print_hex_color(va_arg(args, uint32_t), original_color); break;
                case 'c': print_char_color((char)va_arg(args, int), original_color); break; // char est promu en int
                case '%': print_char_color('%', original_color); break;
                default:
                    print_char_color('%', original_color);
                    print_char_color(format[i], original_color);
                    break;
            }
        } else {
            print_char_color(format[i], original_color);
        }
    }
    va_end(args);
}

void screen_init() {
    set_text_color_attr(vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK));
    clear_screen();
    enable_cursor(14, 15); // Curseur bloc en bas (pour police 8x16 scanlines)
    update_cursor(cursor_x, cursor_y);
}