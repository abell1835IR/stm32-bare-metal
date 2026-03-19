TARGET = led

CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size
GDB     = arm-none-eabi-gdb

CFLAGS  = -mcpu=cortex-m0 -mthumb -O0 -g3 -ffreestanding -Wall -Wextra
LDFLAGS = -T src/linker.ld -nostartfiles

SRCS = src/main.c src/startup.s

all: $(TARGET).elf

$(TARGET).elf: $(SRCS) src/linker.ld
	$(CC) $(CFLAGS) $(SRCS) $(LDFLAGS) -o $@
	$(SIZE) $@

flash: $(TARGET).elf
	openocd -f stm32f0x.cfg -c "program $(TARGET).elf verify reset exit"

ocd:
	openocd -f stm32f0x.cfg

gdb: $(TARGET).elf
	$(GDB) $(TARGET).elf 

clean:
	rm -f $(TARGET).elf $(TARGET).bin
