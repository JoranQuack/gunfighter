/** @file   score_screen.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  Score screen module for the shooter game.
            Displays current player score after each hit with LED feedback.
            Shows score briefly before returning to gameplay or ending game
*/

#ifndef SCORE_SCREEN_H
#define SCORE_SCREEN_H

#include <stdbool.h>
#include <stdint.h>

/** Initialise the score screen with current score and hit status
    @param player_score current score of the local player
    @param i_won true if local player won this round (hit opponent) */
void score_screen_init(uint8_t player_score, bool i_won);

/** Update the score screen timing and display
    @return true if ready to transition back to game, false otherwise */
bool score_screen_update(void);

/** Reset score screen display with new score value
    @param player_score updated player score to display */
void score_screen_reset(uint8_t player_score);

#endif