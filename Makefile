all:
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -nostdlib -T linker.ld startup.c main.c -o firmware.elf &&\
	arm-none-eabi-objcopy -O binary firmware.elf firmware.bin
flash:
	st-flash write firmware.bin 0x08000000

asm:
	arm-none-eabi-gcc -S  -mcpu=cortex-m4 -mthumb -nostdlib -T linker.ld startup.c main.c

