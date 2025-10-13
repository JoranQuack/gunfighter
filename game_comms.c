/** @file   bullet.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   13/10/2025
    @brief  Communication module implementation for the shooter game.
*/

#include "game_comms.h"
#include "ir_uart.h"

void game_comms_init(void) { ir_uart_init(); }

bool game_comms_check_for_data(void) { return ir_uart_read_ready_p(); }

bool game_comms_receive_bullet(uint8_t *y_position) {
  if (!y_position || !game_comms_check_for_data()) {
    return false;
  }

  *y_position = ir_uart_getc();
  return true;
}

bool game_comms_send_bullet(uint8_t y_position) {
  ir_uart_putc(y_position);
  return true;
}