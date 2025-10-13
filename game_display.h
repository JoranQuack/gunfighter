/** @file   game_display.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Display module for the shooter game.
*/

#ifndef GAME_DISPLAY_H
#define GAME_DISPLAY_H

#include "bullet.h"
#include "player.h"

/** Initialize the display */
void game_display_init(int rate);

/** Clear the entire display */
void game_display_clear(void);

/** Display the player at their current position
    @param player pointer to player struct */
void game_display_player(const Player *player);

/** Display all bullets
    @param manager pointer to bullet manager struct */
void game_display_bullets(const BulletManager *manager);

/** Complete display update - clears screen and renders all game objects
    @param player pointer to player struct
    @param manager pointer to bullet manager struct */
void game_display_update(const Player *player, const BulletManager *manager);

#endif