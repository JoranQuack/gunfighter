/** @file   player.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  Player module for the shooter game.
            This module manages player position, movement constraints, and
            shooting cooldown mechanics.
*/

#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>
#include <stdint.h>

/** Player structure containing position and timing state */
typedef struct {
  uint8_t pos;                   /** Current Y position (vertical) */
  uint16_t shoot_cooldown_timer; /** Remaining ticks before can shoot again */
} Player;

/** Initialise the player at the starting position
    @param player pointer to player struct */
void player_init(Player *player);

/** Move player up (north) one position
    @param player pointer to player struct */
void player_move_up(Player *player);

/** Move player down (south) one position
    @param player pointer to player struct */
void player_move_down(Player *player);

/** Get the current player Y position
    @param player pointer to player struct
    @return current player Y position, 0 if player is invalid */
uint8_t player_get_position(const Player *player);

/** Update player timers (call this regularly at game tick rate)
    @param player pointer to player struct */
void player_update_timers(Player *player);

/** Check if player can shoot (cooldown has expired)
    @param player pointer to player struct
    @return true if player can shoot, false otherwise */
bool player_can_shoot(const Player *player);

/** Set shooting cooldown after firing a bullet
    @param player pointer to player struct */
void player_set_shoot_cooldown(Player *player);

#endif