/** @file   start_screen.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  Start screen module for the shooter game.
            Manages the initial game state where players ready up
*/

#ifndef START_SCREEN_H
#define START_SCREEN_H

#include <stdbool.h>

/** State enumeration for the start screen progression */
typedef enum {
  START_SHOWING_START,   /**< Displaying "START" text, waiting for input */
  START_SHOWING_READY,   /**< Displaying "READY" text after player input */
  START_WAITING_OPPONENT /**< Waiting for opponent to become ready */
} StartScreenState;

/** Initialise the start screen subsystem
    @post LED is initialised and turned off, screen shows START message,
          ready states are reset to false */
void start_screen_init(void);

/** Update the start screen state and handle communications
    @return true if both players are ready and game should begin
    @post Processes incoming ready/go signals, updates LED state,
          sends go signal when both players ready */
bool start_screen_update(void);

/** Handle navigation switch input for start screen
    @return true if screen state changed due to input
    @post Player may transition to ready state and send ready signal */
bool start_screen_handle_input(void);

/** Get current start screen state
    @return current state enumeration value */
StartScreenState start_screen_get_state(void);

/** Reset start screen to initial state for game restart
    @post All ready flags cleared, LED off, back to START display */
void start_screen_reset(void);

#endif