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

/** Initialize the score screen
    @param my_score current player score
    @param i_won if the current player has won this round */
void score_screen_init(uint8_t my_score, bool i_won);

/** Update the score screen (call regularly)
    @return true if ready to transition back to game, false otherwise */
bool score_screen_update(void);

/** Reset score screen to initial state with new scores
    @param my_score current player score */
void score_screen_reset(uint8_t my_score);

#endif