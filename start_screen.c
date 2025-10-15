/** @file   start_screen.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  Start screen module implementation for the shooter game.
            Manages the initial sync, ready-up sequence, LED feedback, and
            transition to game state.
*/

#include "start_screen.h"
#include "game_comms.h"
#include "game_config.h"
#include "game_display.h"
#include "led.h"
#include "navswitch.h"

static StartScreenState state; /** Current start screen state */
static bool opponent_ready;    /** Whether opponent has signaled ready */
static bool self_ready;        /** Whether local player is ready */

void start_screen_init(void) {
  led_init();

  state = START_SHOWING_START;
  opponent_ready = false;
  self_ready = false;

  // Turn off LED initially
  led_set(LED1, false);
}

bool start_screen_update(void) {
  // Check for incoming communications
  CommType type;
  uint8_t value;
  if (game_comms_receive(&type, &value)) {
    if (type == Ready) {
      opponent_ready = true;
      led_set(LED1, true);
    } else if (type == Go) {
      self_ready = true;
      opponent_ready = true;
    }
  }

  // Return true if both players are ready
  if (self_ready && opponent_ready) {
    led_set(LED1, false);
    game_comms_send(Go, 0);
    return true;
  }
  return false;
}

bool start_screen_handle_input(void) {
  navswitch_update();

  if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
    switch (state) {
    case START_SHOWING_START:
      // Transition to ready state
      state = START_SHOWING_READY;
      self_ready = true;
      game_display_set_message(MSG_READY);

      // Send ready signal to opponent
      game_comms_send(Ready, 0);

      if (opponent_ready) {
        state = START_WAITING_OPPONENT;
      }
      return true;

    case START_SHOWING_READY:
      // Already ready, no action needed
      break;

    case START_WAITING_OPPONENT:
      // Already ready, waiting for opponent
      break;
    }
  }

  return false;
}

StartScreenState start_screen_get_state(void) { return state; }

void start_screen_reset(void) {
  state = START_SHOWING_START;
  opponent_ready = false;
  self_ready = false;
  led_set(LED1, false);

  game_display_set_message(MSG_START);
}