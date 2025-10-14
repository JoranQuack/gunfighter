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

/** Type of communication  */
typedef enum { Ready, Go, BulletPos, Hit, Stop } CommType;

/** Initialize the communication module */
void game_comms_init(void);

/** Check for incoming bullet data
    @return true if data received, false otherwise */
bool game_comms_check_for_data(void);

/** Receive any data
    @param type pointer to store the type of communication
    @param value pointer to store received value
    @return true if data received successfully, false otherwise */
bool game_comms_receive(CommType *type, uint8_t *value);

/** Send any data
    @param type type of communcation
    @param value value to send, can include: bullet position, score, etc.
    @return true if data sent successfully, false otherwise */
bool game_comms_send(CommType type, uint8_t value);

#endif