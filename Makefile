# Makefile - TinyOS-4

# ---------- שמות ----------
TARGET   = tinyos
BUILD    = build
ELF      = $(BUILD)/$(TARGET).elf

# ---------- כלים ----------
CC       = arm-none-eabi-gcc
SIZE     = arm-none-eabi-size
OPENOCD  = openocd
BOARD    = board/st_nucleo_f4.cfg

# ---------- קבצים ----------
SRCS     = startup/startup.c app/main.c drivers/uart.c drivers/systick.c kernel/kernel.c
HEADERS  = drivers/stm32f401.h drivers/uart.h drivers/systick.h kernel/kernel.h
LDSCRIPT = startup/linker.ld

# ---------- דגלים ----------
CPUFLAGS = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPUFLAGS) -O0 -g -Wall -Wextra -ffreestanding -Idrivers -Ikernel
LDFLAGS  = $(CPUFLAGS) -nostdlib -T $(LDSCRIPT) -Wl,-Map=$(BUILD)/$(TARGET).map

# ---------- פקודות שתלויות במערכת ההפעלה ----------
ifeq ($(OS),Windows_NT)
  MKDIR = if not exist $(BUILD) mkdir $(BUILD)
  RMDIR = if exist $(BUILD) rmdir /s /q $(BUILD)
else
  MKDIR = mkdir -p $(BUILD)
  RMDIR = rm -rf $(BUILD)
endif

# ---------- מטרות ----------
.PHONY: all flash debug clean

all: $(ELF)

$(ELF): $(SRCS) $(HEADERS) $(LDSCRIPT)
	$(MKDIR)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	$(SIZE) $@

flash: $(ELF)
	$(OPENOCD) -f $(BOARD) -c "program $(ELF) verify reset exit"

debug: $(ELF)
	$(OPENOCD) -f $(BOARD)

clean:
	$(RMDIR)