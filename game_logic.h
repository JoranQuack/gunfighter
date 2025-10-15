/** @file   game_logic.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Game logic module for the shooter game.
*/

#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "bullet.h"
#include "player.h"

/** Enum to define what state the game is in currently */
typedef enum { Start, InGame, ShowScores, End } GameState;

/** Initialize the game logic module */
void game_logic_init(void);

/** Handle navswitch input and update player/bullets */
void game_logic_handle_input(void);

/** Update bullet */
void game_logic_update_bullets(void);

/** Handle bullet hit, checking if player is there and updating score */
void game_logic_handle_bullet_hit(uint8_t y_position);

/** Handle incoming communications (bullets from opponent) */
void game_logic_handle_communications(void);

/** Send bullet to opponent
    @param y_position y pos of the bullet */
void game_logic_bullet_send(uint8_t y_position);

/** Get pointer to the player object
    @return pointer to player struct */
Player *game_logic_get_player(void);

/** Get pointer to the bullet manager
    @return pointer to bullet manager struct */
BulletManager *game_logic_get_bullet_manager(void);

/** Get current game state
    @return current game state */
GameState game_logic_get_state(void);

/** Get current player score
    @return player score */
uint8_t game_logic_get_score(void);

/** Get opponent score
    @return opponent score */
uint8_t game_logic_get_opponent_score(void);

/** Get message string */
char *game_logic_get_message(void);

/** Check if game should end (someone reached winning score)
    @return true if game should end, false otherwise */
bool game_logic_should_end_game(void);

/** Restart the entire game (reset scores and return to start) */
void game_logic_restart_game(void);

#endif