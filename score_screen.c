/** @file   score_screen.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  Score screen module implementation for the shooter game.
            Displays current score after each hit
*/

#include "score_screen.h"
#include "game_config.h"
#include "game_display.h"
#include "led.h"
#include <stdint.h>
#include <stdio.h>

static uint8_t my_score;                        /** Current player score */
static char score_text[SCORE_TEXT_BUFFER_SIZE]; /** Buffer for score display */
static uint32_t counter; /** Timer counter for display duration */

void score_screen_init(uint8_t player_score, bool i_won) {
  my_score = player_score;
  counter = 0;

  // Format score text
  snprintf(score_text, sizeof(score_text), "%d", my_score);

  // show scores
  game_display_set_message(score_text);

  // Set LED based on whether this player won the round
  led_set(LED1, i_won);
}

bool score_screen_update(void) {
  counter++;
  if (counter > SCORE_SCREEN_DISPLAY_DURATION) {
    led_set(LED1, false);
    return true;
  }
  return false;
}

void score_screen_reset(uint8_t player_score) {
  my_score = player_score;
  led_set(LED1, false);

  // Update score text
  snprintf(score_text, sizeof(score_text), "%d", my_score);
  game_display_set_message(score_text);
}