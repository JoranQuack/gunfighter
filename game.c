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
#include "system.h"
#include "tinygl.h"

#define PACER_RATE 500
#define MESSAGE_RATE 10

void display_character(char character) {
  char buffer[2];
  buffer[0] = character;
  buffer[1] = '\0';
  tinygl_text(buffer);
}
int main(void) {
  char character = 'A';

  system_init();
  tinygl_init(PACER_RATE);
  tinygl_font_set(&font5x7_1);
  tinygl_text_speed_set(MESSAGE_RATE);
  navswitch_init();

  /* TODO: Initialise IR driver.  */
  ir_uart_init();

  pacer_init(PACER_RATE);

  while (1) {
    pacer_wait();
    tinygl_update();
    navswitch_update();

    if (navswitch_push_event_p(NAVSWITCH_NORTH))
      character++;

    if (navswitch_push_event_p(NAVSWITCH_SOUTH))
      character--;

    // /* TODO: Transmit the character over IR on a NAVSWITCH_PUSH
    //    event.  */
    if (navswitch_push_event_p(NAVSWITCH_PUSH))
      ir_uart_putc(character);

    if (ir_uart_read_ready_p()) {
      char received = ir_uart_getc();
      if (received >= 'A' && received <= 'Z')
        character = received;
    }

    display_character(character);
  }
}
