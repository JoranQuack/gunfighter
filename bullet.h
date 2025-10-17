/** @file   bullet.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Bullet module for the shooter game. Manages bullet creation,
            movement, and collision detection for both outgoing (player) and
            incoming (opponent) bullets.
*/

#ifndef BULLET_H
#define BULLET_H

#include "game_config.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/** Direction enumeration for bullet movement */
typedef enum {
  IN, /** Incoming bullet from opponent */
  OUT /** Outgoing bullet from player */
} Direction;

/** Bullet structure containing position and movement direction */
typedef struct {
  uint8_t x;
  uint8_t y;
  Direction direction; /** Movement direction (IN or OUT) */
} Bullet;

/** Bullet manager structure to handle multiple bullets and shooting state */
typedef struct {
  Bullet bullets[MAX_BULLETS]; /** Array of active bullets */
  size_t num_bullets;          /** Current number of active bullets */
  bool is_shooting;            /** Flag to prevent rapid fire */
} BulletManager;

/** Initialise the bullet manager
    @param manager pointer to bullet manager structure */
void bullet_manager_init(BulletManager *manager);

/** Create a new bullet at the specified position
    @param manager pointer to bullet manager structure
    @param start_y starting Y position for the bullet
    @return true if bullet was created successfully, false if failed */
bool bullet_create(BulletManager *manager, uint8_t start_y);

/** Create an incoming bullet (from opponent player)
    @param manager pointer to bullet manager struct
    @param y_position y position for the incoming bullet
    @return true if bullet was created successfully, false if failed */
bool bullet_create_incoming(BulletManager *manager, uint8_t y_position);

/** Removes a bullet from the manager
    @param manager pointer to bullet manager structure
    @param index index of the bullet to remove */
void bullet_remove(BulletManager *manager, size_t index);

/** Update all bullet positions
    @param manager pointer to bullet manager structure */
void bullet_update_all(BulletManager *manager);

/** Get the current number of bullets
    @param manager pointer to bullet manager structure
    @return number of active bullets, 0 if manager is invalid */
size_t bullet_get_count(const BulletManager *manager);

/** Get bullet at specified index
    @param manager pointer to bullet manager structure
    @param index bullet index to retrieve */
const Bullet *bullet_get(const BulletManager *manager, size_t index);

#endif