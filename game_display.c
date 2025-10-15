/** @file   game_display.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Display module implementation for the shooter game.
*/

#include "game_display.h"
#include "../fonts/font5x7_1.h"
#include "bullet.h"
#include "game_logic.h"
#include "player.h"
#include "tinygl.h"

#define MESSAGE_RATE 50

static bool messageMode = true;
static bool isUpdated = false;

void game_display_init(int rate) {
  tinygl_init(rate);
  tinygl_font_set(&font5x7_1);
  tinygl_text_speed_set(MESSAGE_RATE);
  tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
}

void game_display_player(void) {
  uint8_t pos = player_get_position(game_logic_get_player());

  // Player is always in right column (x=4)
  tinygl_pixel_set(tinygl_point(4, pos), 1);
}

void game_display_bullets(void) {
  size_t bullet_count = bullet_get_count(game_logic_get_bullet_manager());
  for (size_t i = 0; i < bullet_count; i++) {
    const Bullet *bullet = bullet_get(game_logic_get_bullet_manager(), i);
    if (bullet && bullet->x < TINYGL_WIDTH && bullet->y < TINYGL_HEIGHT) {
      tinygl_pixel_set(tinygl_point(bullet->x, bullet->y), 1);
    }
  }
}

void game_display_set_message_mode(bool mode) {
  messageMode = mode;
  isUpdated = false;
}

void game_display_update(void) {
  tinygl_clear();

  if (messageMode) {
    if (!isUpdated) {
      tinygl_text(game_logic_get_message());
      isUpdated = true;
    }
  } else {
    game_display_player();
    game_display_bullets();
  }
  tinygl_update();
}