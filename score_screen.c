/** @file   score_screen.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  Score screen module implementation for the shooter game.
*/

#include "score_screen.h"
#include "game_comms.h"
#include "led.h"
#include "navswitch.h"
#include "tinygl.h"
#include <stdio.h>

static ScoreScreenState state;
static bool opponent_ready;
static bool self_ready;
static uint8_t my_score;
static char score_text[16];

void score_screen_init(uint8_t player_score) {
  state = SCORE_SHOWING_SCORES;
  opponent_ready = false;
  self_ready = false;
  my_score = player_score;

  // Format score text
  snprintf(score_text, sizeof(score_text), "%d", my_score);

  // Clear display and show scores
  tinygl_clear();
  tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
  tinygl_text_dir_set(TINYGL_TEXT_DIR_ROTATE);
  tinygl_text(score_text);

  // Turn off LED
  led_set(LED1, false);
}

bool score_screen_update(void) {
  CommType type;
  uint8_t value;
  if (game_comms_receive(&type, &value)) {
    if (type == Ready) {
      opponent_ready = true;
      if (self_ready) {
        state = SCORE_BOTH_READY;
      }
    }
  }

  tinygl_update();
  return (state == SCORE_BOTH_READY);
}

bool score_screen_handle_input(void) {
  navswitch_update();

  if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
    if (state == SCORE_SHOWING_SCORES) {
      state = SCORE_READY_TO_CONTINUE;
      self_ready = true;

      tinygl_clear();
      tinygl_text("READY");
      led_set(LED1, true);
      game_comms_send(Ready, 0);

      if (opponent_ready) {
        state = SCORE_BOTH_READY;
      }
      return true;
    }
  }

  return false;
}

ScoreScreenState score_screen_get_state(void) { return state; }

void score_screen_reset(uint8_t player_score) {
  my_score = player_score;
  state = SCORE_SHOWING_SCORES;
  opponent_ready = false;
  self_ready = false;
  led_set(LED1, false);

  // Update score text
  snprintf(score_text, sizeof(score_text), "%d", my_score);
  tinygl_clear();
  tinygl_text(score_text);
}