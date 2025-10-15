/** @file   game_comms.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   13/10/2025
    @brief  Communication module for the shooter game.
            Handles IR communication between two game devices for
   synchronization, bullet transmission, hit detection, and ready-up signaling.
*/

#ifndef GAME_COMMS_H
#define GAME_COMMS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/** Enumeration of communication message types */
typedef enum {
  Ready,     /** Player ready signal during start sequence */
  Go,        /** Both players ready, start game signal */
  BulletPos, /** Bullet position data transmission */
  Hit        /** Hit confirmation with score data */
} CommType;

/** Initialise the communication module */
void game_comms_init(void);

/** Check for incoming bullet data
    @return true if data received, false otherwise */
bool game_comms_check_for_data(void);

/** Receive a communication message from opponent
    @param type pointer to store the received communication type
    @param value pointer to store the received data value
    @return true if message received successfully, false otherwise */
bool game_comms_receive(CommType *type, uint8_t *value);

/** Send a communication message to opponent
    @param type type of communication to send
    @param value data value to transmit (position, score, etc.)
    @return true if message sent successfully, false otherwise */
bool game_comms_send(CommType type, uint8_t value);

#endif