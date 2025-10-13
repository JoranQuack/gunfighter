/** @file   bullet.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   13/10/2025
    @brief  Communication module for the shooter game.
*/

#ifndef GAME_COMMS_H
#define GAME_COMMS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/** Initialize the communication module */
void game_comms_init(void);

/** Check for incoming bullet data
    @return true if data received, false otherwise */
bool game_comms_check_for_data(void);

/** Receive bullet data
    @param y_position pointer to store received Y position
    @return true if data received successfully, false otherwise */
bool game_comms_receive_bullet(uint8_t *y_position);

/** Send bullet data
    @param y_position Y position of the bullet to send
    @return true if data sent successfully, false otherwise */
bool game_comms_send_bullet(uint8_t y_position);

#endif