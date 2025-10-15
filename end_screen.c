/** @file   end_screen.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  End screen module implementation for the shooter game.
*/

#include "end_screen.h"
#include "game_display.h"
#include "led.h"
#include "navswitch.h"
#include "tinygl.h"
#include <stdio.h>

static bool restart_requested;
static char end_text[32];
static bool has_won;

void end_screen_init(bool i_won) {
  restart_requested = false;
  has_won = i_won;

  // Format end text
  if (i_won) {
    snprintf(end_text, sizeof(end_text), "YOU WIN!");
    // Flash LED
    led_set(LED1, true);
  } else {
    snprintf(end_text, sizeof(end_text), "YOU LOSE :(");
    // Turn off LED
    led_set(LED1, false);
  }

  // show end text
  game_display_set_message(end_text);
}

bool end_screen_update(void) {
  static bool led_on = false;
  static uint8_t counter = 0;

  if (led_on) {
    led_set(LED1, true);
  } else {
    led_set(LED1, false);
  }

  if (counter > 50 && has_won) {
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