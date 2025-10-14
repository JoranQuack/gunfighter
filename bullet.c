/** @file   bullet.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Bullet module implementation for the shooter game.
*/

#include "bullet.h"
#include "game_logic.h"

#define BULLET_START_X 4
#define BULLET_MIN_X 0
#define BULLET_MAX_X 4
#define BULLET_MAX_Y 6

void bullet_manager_init(BulletManager *manager) {
  if (manager) {
    manager->num_bullets = 0;
    manager->is_shooting = false;
  }
}

bool bullet_create(BulletManager *manager, uint8_t start_y) {
  if (!manager || manager->is_shooting || manager->num_bullets >= MAX_BULLETS) {
    return false;
  }

  manager->is_shooting = true;
  Bullet new_bullet = {.x = BULLET_START_X, .y = start_y, .direction = OUT};
  manager->bullets[manager->num_bullets] = new_bullet;
  manager->num_bullets++;
  return true;
}

bool bullet_create_incoming(BulletManager *manager, uint8_t y_position) {
  if (!manager || manager->num_bullets >= MAX_BULLETS) {
    return false;
  }

  Bullet incoming_bullet = {
      .x = BULLET_MIN_X, .y = y_position, .direction = IN};
  manager->bullets[manager->num_bullets] = incoming_bullet;
  manager->num_bullets++;
  return true;
}

void bullet_remove(BulletManager *manager, size_t index) {
  if (!manager || index >= manager->num_bullets) {
    return;
  }

  for (size_t i = index; i < manager->num_bullets - 1; i++) {
    manager->bullets[i] = manager->bullets[i + 1];
  }
  manager->num_bullets--;
  manager->is_shooting = false;
}

void bullet_update_all(BulletManager *manager) {
  if (!manager) {
    return;
  }

  for (size_t i = 0; i < manager->num_bullets; i++) {
    if (manager->bullets[i].direction == OUT) {
      if (manager->bullets[i].x > BULLET_MIN_X) {
        manager->bullets[i].x--;
      } else {
        game_logic_bullet_send(BULLET_MAX_Y - manager->bullets[i].y);
        bullet_remove(manager, i);
        i--; // Adjust index after removal
      }
    } else {
      if (manager->bullets[i].x < BULLET_MAX_X) {
        manager->bullets[i].x++;
      } else {
        game_logic_handle_bullet_hit(manager->bullets[i].y);
        bullet_remove(manager, i);
        i--; // Adjust index after removal
      }
    }
  }
}

size_t bullet_get_count(const BulletManager *manager) {
  return manager ? manager->num_bullets : 0;
}

const Bullet *bullet_get(const BulletManager *manager, size_t index) {
  if (!manager || index >= manager->num_bullets) {
    return NULL;
  }
  return &manager->bullets[index];
}