/** @file   game_comms.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   13/10/2025
    @brief  Communication module implementation for the shooter game.
            Provides an abstraction layer over IR UART for game-specific
            communication including synchronization, bullet data, and scoring.
*/

#include "game_comms.h"
#include "ir_uart.h"
#include <stdint.h>

void game_comms_init(void) { ir_uart_init(); }

bool game_comms_check_for_data(void) { return ir_uart_read_ready_p(); }

bool game_comms_receive(CommType *type, uint8_t *value) {
  if (!type || !value || !game_comms_check_for_data()) {
    return false;
  }
  *type = ir_uart_getc();
  *value = ir_uart_getc();
  return true;
}

bool game_comms_send(CommType type, uint8_t value) {
  ir_uart_putc(type);
  ir_uart_putc(value);
  return true;
}