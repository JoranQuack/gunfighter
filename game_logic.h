/** @file   game_logic.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Game logic module for the shooter game.
            This module serves as the central coordinator for all game systems.
*/

#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "bullet.h"
#include "player.h"

/** Enumeration defining the possible states of the game */
typedef enum {
  Start,      /** Initial state, waiting for players to ready up */
  InGame,     /** Active gameplay state */
  ShowScores, /** Displaying scores after a hit */
  End         /** Game over, showing final results */
} GameState;

/** Initialise the game logic module and all subsystems */
void game_logic_init(void);

/** Process navigation switch input and update player/bullet states */
void game_logic_handle_input(void);

/** Update all bullet positions and handle boundary/collision events */
void game_logic_update_bullets(void);

/** Process a bullet hit at the specified position */
void game_logic_handle_bullet_hit(uint8_t y_position);

/** Process incoming IR communications from opponent */
void game_logic_handle_communications(void);

/** Send bullet position to opponent via IR communication
    @param y_position Y position of the bullet to send */
void game_logic_bullet_send(uint8_t y_position);

/** Get pointer to the player object
    @return pointer to player struct for direct access */
Player *game_logic_get_player(void);

/** Get pointer to the bullet manager
    @return pointer to bullet manager struct for direct access */
BulletManager *game_logic_get_bullet_manager(void);

/** Get current game state
    @return current game state enumeration value */
GameState game_logic_get_state(void);

/** Get current player score
    @return player's current score */
uint8_t game_logic_get_score(void);

/** Get opponent score
    @return opponent's current score */
uint8_t game_logic_get_opponent_score(void);

/** Check if game should end (someone reached winning score)
    @return true if either player has reached WINNING_SCORE */
bool game_logic_should_end_game(void);

/** Restart the entire game (reset scores and return to start state) */
void game_logic_restart_game(void);

#endif