/** @file   game_display.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Display module for the shooter game.
            Manages all rendering operations including game objects and text
*/

#ifndef GAME_DISPLAY_H
#define GAME_DISPLAY_H

/** Initialise the display subsystem with specified refresh rate
    @param rate refresh rate in Hz for the display */
void game_display_init(int rate);

/** Display the player at their current position */
void game_display_player(void);

/** Render all active bullets on the display */
void game_display_bullets(void);

/** Switch display to game mode (shows game objects) */
void game_display_set_game(void);

/** Switch display to message mode and show specified text
    @param message null-terminated string to display */
void game_display_set_message(char *message);

/** Complete display update cycle */
void game_display_update(void);

#endif