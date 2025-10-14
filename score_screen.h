/** @file   score_screen.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  Score screen module for the shooter game.
*/

#ifndef SCORE_SCREEN_H
#define SCORE_SCREEN_H

#include <stdbool.h>
#include <stdint.h>

/** State of the score screen */
typedef enum {
  SCORE_SHOWING_SCORES,
  SCORE_READY_TO_CONTINUE,
  SCORE_BOTH_READY
} ScoreScreenState;

/** Initialize the score screen
    @param my_score current player score */
void score_screen_init(uint8_t my_score);

/** Update the score screen (call regularly)
    @return true if ready to transition back to game, false otherwise */
bool score_screen_update(void);

/** Handle input for score screen
    @return true if state changed, false otherwise */
bool score_screen_handle_input(void);

/** Get current score screen state
    @return current score screen state */
ScoreScreenState score_screen_get_state(void);

/** Reset score screen to initial state with new scores
    @param my_score current player score */
void score_screen_reset(uint8_t my_score);

#endif