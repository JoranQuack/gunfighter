/** @file   end_screen.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   15/10/2025
    @brief  End screen module for the shooter game.
*/

#ifndef END_SCREEN_H
#define END_SCREEN_H

#include <stdbool.h>
#include <stdint.h>

/** Initialize the end screen
    @param i_won true if this player won, false otherwise */
void end_screen_init(bool i_won);

/** Update the end screen
    @return true if player wants to restart */
bool end_screen_update(void);

/** Handle input for end screen
    @return true if restart requested */
bool end_screen_handle_input(void);

#endif