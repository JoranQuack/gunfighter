/** @file   bullet.h
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Bullet module for the shooter game.
*/

#ifndef BULLET_H
#define BULLET_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MAX_BULLETS 5

typedef enum { IN, OUT } Direction;

typedef struct {
  uint8_t x;
  uint8_t y;
  Direction direction;
} Bullet;

typedef struct {
  Bullet bullets[MAX_BULLETS];
  size_t num_bullets;
  bool is_shooting;
} BulletManager;

/** Initialize the bullet manager
    @param manager pointer to bullet manager structure */
void bullet_manager_init(BulletManager *manager);

/** Create a new bullet at the specified position
    @param manager pointer to bullet manager structure
    @param start_y starting Y position for the bullet
    @return true if bullet was created successfully, false if failed */
bool bullet_create(BulletManager *manager, uint8_t start_y);

/** Create an incoming bullet (from other player)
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
    @return number of active bullets */
size_t bullet_get_count(const BulletManager *manager);

/** Get bullet at specified index
    @param manager pointer to bullet manager structure
    @param index bullet index
    @return pointer to bullet or NULL if invalid index */
const Bullet *bullet_get(const BulletManager *manager, size_t index);

#endif