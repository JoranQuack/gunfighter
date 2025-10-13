/** @file   game_display.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Display module implementation for the shooter game.
*/

#include "game_display.h"
#include "tinygl.h"

void game_display_init(int rate) { tinygl_init(rate); }

void game_display_clear(void) { tinygl_clear(); }

void game_display_player(const Player *player) {
  if (!player) {
    return;
  }

  uint8_t pos = player_get_position(player);

  // Player is always in right column (x=4)
  tinygl_pixel_set(tinygl_point(4, pos), 1);
}

void game_display_bullets(const BulletManager *manager) {
  if (!manager) {
    return;
  }

  size_t bullet_count = bullet_get_count(manager);
  for (size_t i = 0; i < bullet_count; i++) {
    const Bullet *bullet = bullet_get(manager, i);
    if (bullet && bullet->x < TINYGL_WIDTH && bullet->y < TINYGL_HEIGHT) {
      tinygl_pixel_set(tinygl_point(bullet->x, bullet->y), 1);
    }
  }
}

void game_display_update(const Player *player, const BulletManager *manager) {
  tinygl_clear();
  game_display_player(player);
  game_display_bullets(manager);
  tinygl_update();
}