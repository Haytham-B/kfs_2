#include <screen.h>
#include <keyboard.h>
#include <stdint.h>
#include <gdt.h>

#define PROMPT "KFS2> "
#define MAX_CMD_BUFFER_SIZE 128

int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) { s1++; s2++; }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

void print_kernel_stack(int num_dwords) {
    uint32_t esp;
    asm volatile("mov %%esp, %0" : "=r"(esp));
    printk("\n--- Contenu de la Pile Noyau (depuis ESP=0x%x) ---\n", esp);
    uint32_t* stack_ptr = (uint32_t*)esp;
    for (int i = 0; i < num_dwords; ++i) {
        printk("  [0x%x]: 0x%x\n", (uint32_t)&stack_ptr[i], stack_ptr[i]);
    }
    printk("--- Fin de la Pile ---\n");
}

void cmd_help() {
    printk("KFS Shell - Commandes disponibles:\n");
    printk("  help    - Affiche cette aide\n");
    printk("  clear   - Efface l'ecran\n");
    printk("  stack   - Affiche le contenu de la pile noyau\n");
    printk("  panic   - Provoque une faute de protection (test)\n");
}

void cmd_clear() { clear_screen(); }
void cmd_panic() { asm volatile("int $0x0"); }

void execute_command(char* buffer) {
    if (buffer[0] == '\0') return;
    if (strcmp(buffer, "help") == 0) cmd_help();
    else if (strcmp(buffer, "clear") == 0) cmd_clear();
    else if (strcmp(buffer, "panic") == 0) cmd_panic();
    else if (strcmp(buffer, "stack") == 0) print_kernel_stack(10);
    else printk("Commande inconnue: '%s'\n", buffer);
}

void read_command(char* buffer, int max_size) {
    int index = 0;
    char c = 0;
    while (index < max_size - 1) {
        c = kgetc();
        if (c == '\n') {
            print_char('\n');
            break;
        } else if (c == '\b') {
            if (index > 0) {
                index--;
                print_char('\b');
            }
        } else {
            buffer[index++] = c;
            print_char(c);
        }
    }
    buffer[index] = '\0';
}

void kmain(void) {
    init_gdt();
    screen_init();
    keyboard_init();

    uint8_t color = vga_entry_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    print_string_color("KFS_2: GDT initialisee.\n", color);
    print_string("Tapez 'help' pour la liste des commandes.\n\n");

    char command_buffer[MAX_CMD_BUFFER_SIZE];
    while (1) {
        print_string(PROMPT);
        read_command(command_buffer, MAX_CMD_BUFFER_SIZE);
        execute_command(command_buffer);
    }
}