/** @file   end_screen.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  End screen module implementation for the shooter game.
            Displays final game results with visual feedback. For victories,
            the LED flashes; for defeats, the LED remains off. Handles restart
            input to begin a new game session.
*/

#include "end_screen.h"
#include "game_config.h"
#include "game_display.h"
#include "led.h"
#include "navswitch.h"
#include "tinygl.h"
#include <stdio.h>

static bool restart_requested; /** Flag indicating restart was requested */
static char end_text[END_TEXT_BUFFER_SIZE]; /** Buffer for end screen message */
static bool has_won; /** Whether local player won the game */

void end_screen_init(bool i_won) {
  restart_requested = false;
  has_won = i_won;

  // Format end text
  if (i_won) {
    snprintf(end_text, sizeof(end_text), MSG_YOU_WIN);
    // Turn on LED for winner
    led_set(LED1, true);
  } else {
    snprintf(end_text, sizeof(end_text), MSG_YOU_LOSE);
    // Turn off LED for loser
    led_set(LED1, false);
  }

  // show end text
  game_display_set_message(end_text);
}

bool end_screen_update(void) {
  static bool led_on = false;
  static uint8_t counter = 0;

  // LED flashing
  if (led_on) {
    led_set(LED1, true);
  } else {
    led_set(LED1, false);
  }

  if (counter > END_SCREEN_LED_FLASH_PERIOD && has_won) {
    led_on = !led_on;
    counter = 0;
  } else {
    counter++;
  }

  tinygl_update();
  return restart_requested;
}

bool end_screen_handle_input(void) {
  navswitch_update();

  if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
    restart_requested = true;
    return true;
  }

  return false;
}