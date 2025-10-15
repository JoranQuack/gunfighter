/** @file   start_screen.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  Start screen module for the shooter game.
*/

#ifndef START_SCREEN_H
#define START_SCREEN_H

#include <stdbool.h>

/** State of the start screen */
typedef enum {
  START_SHOWING_START,   // Showing "START" text
  START_SHOWING_READY,   // Showing "READY" text with blue LED
  START_WAITING_OPPONENT // Waiting for opponent to be ready
} StartScreenState;

/** Initialize the start screen */
void start_screen_init(char *message);

/** Update the start screen (call regularly)
    @return true if ready to transition to game, false otherwise */
bool start_screen_update(void);

/** Handle input for start screen
    @return true if state changed, false otherwise */
bool start_screen_handle_input(char *message);

/** Get current start screen state
    @return current start screen state */
StartScreenState start_screen_get_state(void);

/** Reset start screen to initial state */
void start_screen_reset(char *message);

#endif