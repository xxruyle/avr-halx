MCU=atmega328p
F_CPU=16000000UL
PORT=COM3
BAUD=115200
CC=avr-gcc
OBJCOPY=avr-objcopy
PROJECT_NAME=template

# Directories
SRC_DIR=src
OBJ_DIR=obj
BIN_DIR=bin

# Compiler flags
CFLAGS=-mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os

# Source files - only test.c (halx.h is header-only)
SRC = $(SRC_DIR)/$(PROJECT_NAME).c

# Object files in obj/ directory
OBJ = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC))

# Output files
ELF = $(BIN_DIR)/$(PROJECT_NAME).elf
HEX = $(BIN_DIR)/$(PROJECT_NAME).hex

all: $(HEX)

# Create directories if they don't exist
$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

# Link object files to create ELF
$(ELF): $(OBJ) | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

# Compile test source file
$(OBJ_DIR)/$(PROJECT_NAME).o: $(SRC_DIR)/$(PROJECT_NAME).c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Convert ELF to HEX
$(HEX): $(ELF)
	$(OBJCOPY) -O ihex -R .eeprom $< $@

upload: $(HEX)
	avrdude -v -p$(MCU) -carduino -P$(PORT) -b$(BAUD) -D -Uflash:w:$<:i

clean:
	rm -rf $(OBJ_DIR)/* $(BIN_DIR)/*

.PHONY: all upload clean
