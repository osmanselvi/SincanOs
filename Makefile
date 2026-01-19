# Makefile
CC = i686-linux-gnu-gcc
LD = i686-linux-gnu-ld
ASM = nasm

# Kaynak dosyaları bul
C_SOURCES = $(wildcard kernel/*.c drivers/*.c cpu/*.c fs/*.c apps/*.c gui/*.c)
HEADERS = $(wildcard kernel/*.h drivers/*.h cpu/*.h fs/*.h apps/*.h)

# C kaynaklarını .o dosyalarına çevir
OBJ = $(C_SOURCES:.c=.o)

# Derleme bayrakları
CFLAGS = -g -ffreestanding -Wall -Wextra -fno-exceptions -m32

all: myos.bin

# Temel binary oluşturma
myos.bin: boot.o interrupt.o $(OBJ)
	$(LD) -T source/linker.ld -o $@ $^

# Kernel için object dosyası oluşturma
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Assembly başlangıç dosyası
boot.o: source/boot.asm
	$(ASM) -felf32 $< -o $@

# Interrupt assembly
interrupt.o: cpu/interrupt.asm
	$(ASM) -felf32 $< -o $@

run: myos.bin
	qemu-system-i386 -kernel myos.bin -device isa-debug-exit,iobase=0xf4,iosize=0x04 -usbdevice tablet

clean:
	rm -f *.o *.bin kernel/*.o drivers/*.o myos.bin
