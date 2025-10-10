/** @file   game.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   06/09/2025
    @brief  This file contains the main game logic for the shooter game.
*/

#include "../fonts/font5x7_1.h"
#include "ir_uart.h"
#include "navswitch.h"
#include "pacer.h"
#include "pio.h"
#include "system.h"
#include "tinygl.h"
#include <stdint.h>

#define PACER_RATE 500
#define MESSAGE_RATE 10

typedef struct {
  uint8_t pos;
} Player;

/** Define PIO pins driving LED matrix rows.  */
static const pio_t rows[] = {LEDMAT_ROW1_PIO, LEDMAT_ROW2_PIO, LEDMAT_ROW3_PIO,
                             LEDMAT_ROW4_PIO, LEDMAT_ROW5_PIO, LEDMAT_ROW6_PIO,
                             LEDMAT_ROW7_PIO};

/** Define PIO pins driving LED matrix columns.  */
static const pio_t cols[] = {LEDMAT_COL1_PIO, LEDMAT_COL2_PIO, LEDMAT_COL3_PIO,
                             LEDMAT_COL4_PIO, LEDMAT_COL5_PIO};

void display_start(void) {
  for (int i = 0; i < 7; i++) {
    pio_config_set(rows[i], PIO_OUTPUT_HIGH);
  }
  for (int i = 0; i < 5; i++) {
    pio_config_set(cols[i], PIO_OUTPUT_HIGH);
  }
}

void display_character(char character) {
  char buffer[2];
  buffer[0] = character;
  buffer[1] = '\0';
  tinygl_text(buffer);
}

static void display_player(Player player) {
  for (int i = 0; i < 5; i++) {
    pio_config_set(cols[i], PIO_OUTPUT_HIGH);
  }
  for (int i = 0; i < 7; i++) {
    if (i == player.pos) {
      pio_output_low(rows[i]);
    } else {
      pio_output_high(rows[i]);
    }
  }
  pio_config_set(cols[4], PIO_OUTPUT_LOW);
}

int main(void) {

  system_init();
  Player player = {.pos = 3};
  // tinygl_init(PACER_RATE);
  // tinygl_font_set(&font5x7_1);
  // tinygl_text_speed_set(MESSAGE_RATE);
  // navswitch_init();

  /* Initialise IR driver. */
  // ir_uart_init();

  display_start();

  pacer_init(PACER_RATE);

  while (1) {
    pacer_wait();
    display_player(player);
    // tinygl_update();
    // navswitch_update();

    // if (navswitch_push_event_p(NAVSWITCH_NORTH))
    //   character++;

    // if (navswitch_push_event_p(NAVSWITCH_SOUTH))
    //   character--;

    // /* TODO: Transmit the character over IR on a NAVSWITCH_PUSH
    //    event.  */
    // if (navswitch_push_event_p(NAVSWITCH_PUSH))
    //   ir_uart_putc(character);

    // if (ir_uart_read_ready_p()) {
    //   char received = ir_uart_getc();
    //   if (received >= 'A' && received <= 'Z')
    //     character = received;
    // }

    // display_character(character);
  }
}
