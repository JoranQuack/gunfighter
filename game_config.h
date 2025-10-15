/** @file   game_config.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  Centralised configuration constants for the shooter game.
            This file contains all magic numbers, strings, and game parameters
            used throughout the game modules.
*/

#ifndef GAME_CONFIG_H
#define GAME_CONFIG_H

#include "tinygl.h"

/* =======================================================================================
   DISPLAY AND SCREEN CONSTANTS
   =======================================================================================
 */

/** Display dimensions (derived from TINYGL constants) */
#define SCREEN_WIDTH TINYGL_WIDTH   // 5 columns
#define SCREEN_HEIGHT TINYGL_HEIGHT // 7 rows

/** Maximum coordinate values (0-indexed, so subtract 1 from dimensions) */
#define SCREEN_MAX_X (SCREEN_WIDTH - 1)  // 4
#define SCREEN_MAX_Y (SCREEN_HEIGHT - 1) // 6

/** Minimum coordinate values */
#define SCREEN_MIN_X 0
#define SCREEN_MIN_Y 0

/* =======================================================================================
   PLAYER CONSTANTS
   =======================================================================================
 */

/** Player position constraints and starting position */
#define PLAYER_MIN_POS SCREEN_MIN_Y          // 0
#define PLAYER_MAX_POS SCREEN_MAX_Y          // 6
#define PLAYER_START_POS (SCREEN_HEIGHT / 2) // 3 (middle of screen)
#define PLAYER_COLUMN SCREEN_MAX_X           // 4 (rightmost column)

/** Player shooting cooldown (in game ticks at 100Hz = 0.5 seconds) */
#define PLAYER_SHOOT_COOLDOWN_TICKS 50

/* =======================================================================================
   BULLET CONSTANTS
   =======================================================================================
 */

/** Maximum number of bullets that can exist simultaneously */
#define MAX_BULLETS 5

/** Bullet position constraints */
#define BULLET_MIN_X SCREEN_MIN_X // 0 (leftmost column)
#define BULLET_MAX_X SCREEN_MAX_X // 4 (rightmost column)
#define BULLET_MAX_Y SCREEN_MAX_Y // 6 (bottom row)

/* =======================================================================================
   GAME LOGIC CONSTANTS
   =======================================================================================
 */

/** Score required to win the game */
#define WINNING_SCORE 10

/** Points awarded per successful hit */
#define POINTS_PER_HIT 2

/* =======================================================================================
   DISPLAY MESSAGE CONSTANTS
   =======================================================================================
 */

/** Text messages displayed during the game */
#define MSG_START "START"
#define MSG_READY "READY"
#define MSG_YOU_WIN "YOU WIN!"
#define MSG_YOU_LOSE "YOU LOSE :["

/** Display message settings */
#define MESSAGE_RATE 20
#define MESSAGE_BUFFER_SIZE 32
#define SCORE_TEXT_BUFFER_SIZE 16

/* =======================================================================================
   TASK SCHEDULING CONSTANTS (in Hz)
   =======================================================================================
 */

/** Task execution rates for the main game loop */
#define GAME_LOGIC_TASK_RATE 100    // Player input and game state updates
#define DISPLAY_TASK_RATE 500       // Screen refresh rate
#define BULLET_TASK_RATE 25         // Bullet movement updates
#define COMMUNICATION_TASK_RATE 100 // IR communication polling

/* =======================================================================================
   TIMING CONSTANTS
   =======================================================================================
 */

/** End screen LED flash timing (in update cycles at ~100Hz) */
#define END_SCREEN_LED_FLASH_PERIOD 50

/** Score screen display duration (in update cycles at ~100Hz = 2 seconds) */
#define SCORE_SCREEN_DISPLAY_DURATION 200

/* =======================================================================================
   COMMUNICATION CONSTANTS
   =======================================================================================
 */

/** Communication timeout and retry constants */
#define COMM_TIMEOUT_TICKS 1000
#define COMM_MAX_RETRIES 3

/* =======================================================================================
   BUFFER SIZE CONSTANTS
   =======================================================================================
 */

/** Buffer sizes for various text operations */
#define DISPLAY_MESSAGE_BUFFER_SIZE 16
#define END_TEXT_BUFFER_SIZE 32

#endif // GAME_CONFIG_H