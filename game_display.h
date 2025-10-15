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

/** Display the player at their current position
    @param player pointer to player struct */
void game_display_player(void);

/** Display all bullets
    @param manager pointer to bullet manager struct */
void game_display_bullets(void);

/** Set the display to game mode and update the player and bullets */
void game_display_set_game(Player player, BulletManager manager);

/** Set the display to message mode and update the message */
void game_display_set_message(char *message);

/** Complete display update - clears screen and renders all game objects */
void game_display_update(void);

#endif