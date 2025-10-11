/** @file   player.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/20257
    @brief  Player module for the shooter game.
*/

#ifndef PLAYER_H
#define PLAYER_H

#include <stdint.h>

typedef struct {
  uint8_t pos;
} Player;

/** Initialize the player at the starting position
    @param player pointer to player struct */
void player_init(Player *player);

/** Move player up (north)
    @param player pointer to player struct */
void player_move_up(Player *player);

/** Move player down (south)
    @param player pointer to player struct */
void player_move_down(Player *player);

/** Get the current player position
    @param player pointer to player struct
    @return current player position */
uint8_t player_get_position(const Player *player);

#endif