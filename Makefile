# File:   Makefile
# Author: Joran Le Quellec jl209
#		  Aiswarya Subash  asu106
# Date:   17/10/2025
# Descr:  Makefile for shooter game, containing all required external and internal modules to run the program

# Definitions.
CC = avr-gcc
CFLAGS = -mmcu=atmega32u2 -Os -Wall -Wstrict-prototypes -Wextra -g -I../../drivers -I../../fonts -I../../drivers/avr -I../../utils
OBJCOPY = avr-objcopy
SIZE = avr-size
DEL = rm


# Default target.
all: game.out


# Compile: create object files from C source files.
game.o: game.c ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

player.o: player.c player.h ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

bullet.o: bullet.c bullet.h ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

game_display.o: game_display.c game_display.h ../../drivers/avr/system.h ../../drivers/display.h ../../drivers/ledmat.h ../../utils/font.h ../../utils/tinygl.h
	$(CC) -c $(CFLAGS) $< -o $@

game_logic.o: game_logic.c game_logic.h player.h bullet.h ../../drivers/avr/system.h ../../drivers/display.h ../../drivers/ledmat.h ../../utils/font.h ../../utils/tinygl.h
	$(CC) -c $(CFLAGS) $< -o $@

game_comms.o: game_comms.c game_comms.h ../../drivers/avr/system.h ../../drivers/avr/ir_uart.h
	$(CC) -c $(CFLAGS) $< -o $@

start_screen.o: start_screen.c start_screen.h game_comms.h ../../drivers/navswitch.h ../../drivers/led.h ../../utils/tinygl.h ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

score_screen.o: score_screen.c score_screen.h game_comms.h ../../drivers/navswitch.h ../../drivers/led.h ../../utils/tinygl.h ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

end_screen.o: end_screen.c end_screen.h ../../drivers/navswitch.h ../../drivers/led.h ../../utils/tinygl.h ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

ir_uart.o: ../../drivers/avr/ir_uart.c ../../drivers/avr/ir_uart.h ../../drivers/avr/pio.h ../../drivers/avr/system.h ../../drivers/avr/timer0.h ../../drivers/avr/usart1.h
	$(CC) -c $(CFLAGS) $< -o $@

pio.o: ../../drivers/avr/pio.c ../../drivers/avr/pio.h ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

prescale.o: ../../drivers/avr/prescale.c ../../drivers/avr/prescale.h ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

system.o: ../../drivers/avr/system.c ../../drivers/avr/system.h
	$(CC) -c $(CFLAGS) $< -o $@

timer.o: ../../drivers/avr/timer.c ../../drivers/avr/system.h ../../drivers/avr/timer.h
	$(CC) -c $(CFLAGS) $< -o $@

timer0.o: ../../drivers/avr/timer0.c ../../drivers/avr/bits.h ../../drivers/avr/prescale.h ../../drivers/avr/system.h ../../drivers/avr/timer0.h
	$(CC) -c $(CFLAGS) $< -o $@

usart1.o: ../../drivers/avr/usart1.c ../../drivers/avr/system.h ../../drivers/avr/usart1.h
	$(CC) -c $(CFLAGS) $< -o $@

display.o: ../../drivers/display.c ../../drivers/avr/system.h ../../drivers/display.h ../../drivers/ledmat.h
	$(CC) -c $(CFLAGS) $< -o $@

ledmat.o: ../../drivers/ledmat.c ../../drivers/avr/pio.h ../../drivers/avr/system.h ../../drivers/ledmat.h
	$(CC) -c $(CFLAGS) $< -o $@

navswitch.o: ../../drivers/navswitch.c ../../drivers/avr/delay.h ../../drivers/avr/pio.h ../../drivers/avr/system.h ../../drivers/navswitch.h
	$(CC) -c $(CFLAGS) $< -o $@

led.o: ../../drivers/led.c ../../drivers/avr/system.h ../../drivers/avr/pio.h ../../drivers/led.h
	$(CC) -c $(CFLAGS) $< -o $@

font.o: ../../utils/font.c ../../drivers/avr/system.h ../../utils/font.h
	$(CC) -c $(CFLAGS) $< -o $@

pacer.o: ../../utils/pacer.c ../../drivers/avr/system.h ../../drivers/avr/timer.h ../../utils/pacer.h
	$(CC) -c $(CFLAGS) $< -o $@

tinygl.o: ../../utils/tinygl.c ../../drivers/avr/system.h ../../drivers/display.h ../../utils/font.h ../../utils/tinygl.h
	$(CC) -c $(CFLAGS) $< -o $@

task.o: ../../utils/task.c ../../utils/task.h ../../drivers/avr/system.h ../../drivers/avr/timer.h
	$(CC) -c $(CFLAGS) $< -o $@


# Link: create ELF output file from object files.

game.out: game.o player.o bullet.o game_display.o game_logic.o system.o ir_uart.o pio.o prescale.o timer.o timer0.o usart1.o display.o ledmat.o navswitch.o led.o font.o pacer.o tinygl.o task.o game_comms.o start_screen.o score_screen.o end_screen.o
	$(CC) $(CFLAGS) $^ -o $@ -lm
	$(SIZE) $@


# Target: clean project.
.PHONY: clean
clean:
	-$(DEL) *.o *.out *.hex


# Target: program project.
.PHONY: program
program: game.out
	$(OBJCOPY) -O ihex game.out game.hex
	dfu-programmer atmega32u2 erase; dfu-programmer atmega32u2 flash game.hex; dfu-programmer atmega32u2 start
