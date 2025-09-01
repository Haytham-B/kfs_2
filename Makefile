CC = gcc
AS = nasm
LD = ld

# --- flags de compilation C ---
# -m32:               Compiler pour architecture 32 bits (i386)
# -ffreestanding:     Ne pas supposer la présence d'une bibliothèque standard OS
# -nostdlib:          Ne pas lier la bibliothèque C standard
# -fno-builtin:       Ne pas utiliser les fonctions C intégrées optimisées
# -fno-stack-protector: Désactiver la protection de pile (pas de support noyau pour ça)
# -Wall -Wextra:      Activer tous les avertissements utiles
# -Isrc/include:      Chercher les headers (.h) dans src/include
# -g:                 Inclure les informations de débogage
# -O0:                Désactiver les optimisations pour faciliter le débogage
CFLAGS = -m32 -ffreestanding -nostdlib -fno-builtin -fno-stack-protector -Wall -Wextra -Isrc/include -g -O0

# --- flags de l'assembleur ---
# -f elf:             Format de sortie ELF
ASFLAGS = -f elf

# --- flags de l'éditeur de liens ---
# -m elf_i386:        Utiliser l'émulation i386 pour le lien
# -T linker.ld:       Utiliser notre script de lien personnalisé
LDFLAGS = -m elf_i386 -T linker.ld

# --- Fichiers ---
BUILD_DIR = build
ISO_FILE = kfs.iso
ISO_DIR = iso

# Trouve automatiquement tous les fichiers sources
C_SOURCES = $(wildcard src/*.c) $(wildcard src/**/*.c)
ASM_SOURCES = $(wildcard src/*.asm) $(wildcard src/**/*.asm)

# Génère les noms des fichiers objets (.o) correspondants
C_OBJECTS = $(patsubst src/%.c, $(BUILD_DIR)/%.o, $(C_SOURCES))
ASM_OBJECTS = $(patsubst src/%.asm, $(BUILD_DIR)/%.o, $(ASM_SOURCES))
OBJECTS = $(ASM_OBJECTS) $(C_OBJECTS)

KERNEL_BIN = $(BUILD_DIR)/kernel.bin


all: $(ISO_FILE)

# creation ISO
$(ISO_FILE): $(KERNEL_BIN) grub/grub.cfg
	@echo "Creation de l'image ISO..."
	@mkdir -p $(ISO_DIR)/boot/grub
	@cp $(KERNEL_BIN) $(ISO_DIR)/boot/kernel.bin
	@cp grub/grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	@grub-mkrescue -o $(ISO_FILE) $(ISO_DIR) --xorriso=xorriso
	@echo "Image ISO creee : $(ISO_FILE)"

# Règle pour lier les objets et créer le binaire noyau
$(KERNEL_BIN): $(OBJECTS) linker.ld
	@echo "Edition des liens (linking) du noyau..."
	@$(LD) $(LDFLAGS) -o $(KERNEL_BIN) $(OBJECTS)
	@echo "Binaire noyau cree : $(KERNEL_BIN)"

# Règle générique pour compiler les fichiers C (.c -> .o)
$(BUILD_DIR)/%.o: src/%.c
	@mkdir -p $(@D)
	@echo "Compilation C : $<"
	@$(CC) $(CFLAGS) -c $< -o $@

# Règle générique pour assembler les fichiers ASM (.asm -> .o)
$(BUILD_DIR)/%.o: src/%.asm
	@mkdir -p $(@D)
	@echo "Assemblage : $<"
	@$(AS) $(ASFLAGS) $< -o $@

# Règle pour lancer QEMU avec l'ISO
run: $(ISO_FILE)
	@echo "Lancement de QEMU..."
	@qemu-system-i386 -cdrom $(ISO_FILE) -m 128M -display gtk

# Règle pour nettoyer les fichiers objets et binaires
clean:
	@echo "Nettoyage des fichiers de construction..."
	@rm -rf $(BUILD_DIR)

fclean: clean
	@echo "Nettoyage complet..."
	@rm -f $(ISO_FILE)
	@rm -rf $(ISO_DIR)

.PHONY: all run clean fclean