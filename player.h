/** @file   player.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/20257
    @brief  Player module for the shooter game.
*/

#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
  uint8_t pos;
  uint16_t shoot_cooldown_timer;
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

/** Update player timers (call this regularly)
    @param player pointer to player struct */
void player_update_timers(Player *player);

/** Check if player can shoot (cooldown expired)
    @param player pointer to player struct
    @return true if player can shoot, false otherwise */
bool player_can_shoot(const Player *player);

/** Set shooting cooldown after firing
    @param player pointer to player struct */
void player_set_shoot_cooldown(Player *player);

#endif