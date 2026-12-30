CC      = arm-none-eabi-gcc
OBJDUMP = arm-none-eabi-objdump
SIZE    = arm-none-eabi-size

CFLAGS  = -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra -ffreestanding
LDFLAGS = -T linker.ld -nostdlib -Wl,--gc-sections -Wl,-Map=build/firmware.map

TARGET  = build/firmware.elf
SRCS    = startup.c main.c

all: $(TARGET)

$(TARGET): $(SRCS) linker.ld
	mkdir -p build
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $(TARGET)
	$(SIZE) $(TARGET)

run: $(TARGET)
	renode renode.resc

clean:
	rm -rf build