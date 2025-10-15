/** @file   game_display.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Display module implementation for the shooter game.
            Manages all rendering operations including game objects and text
*/

#include "game_display.h"
#include "../fonts/font5x5_1.h"
#include "bullet.h"
#include "game_config.h"
#include "game_logic.h"
#include "player.h"
#include "tinygl.h"
#include <stdio.h>

static bool messageMode = true; /** Current display mode flag */
static char print_message[DISPLAY_MESSAGE_BUFFER_SIZE]; /** Buffer for display
                                                           messages */

void game_display_init(int rate) {
  tinygl_init(rate);
  tinygl_font_set(&font5x5_1);
  tinygl_text_speed_set(MESSAGE_RATE);
  tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);
  tinygl_text_dir_set(TINYGL_TEXT_DIR_ROTATE);
  game_display_set_message(MSG_START);
}

void game_display_player(void) {
  uint8_t pos = player_get_position(game_logic_get_player());

  // Player is always in right column
  tinygl_pixel_set(tinygl_point(PLAYER_COLUMN, pos), 1);
}

void game_display_bullets(void) {
  size_t bullet_count = bullet_get_count(game_logic_get_bullet_manager());
  for (size_t i = 0; i < bullet_count; i++) {
    const Bullet *bullet = bullet_get(game_logic_get_bullet_manager(), i);
    if (bullet && bullet->x < SCREEN_WIDTH && bullet->y < SCREEN_HEIGHT) {
      tinygl_pixel_set(tinygl_point(bullet->x, bullet->y), 1);
    }
  }
}

void game_display_set_message(char *message) {
  messageMode = true;
  if (messageMode) {
    tinygl_clear();
    snprintf(print_message, sizeof(print_message), " %s", message);
    tinygl_text(print_message);
  }
}

void game_display_set_game(void) { messageMode = false; }

void game_display_update(void) {
  if (!messageMode) {
    tinygl_clear();
    game_display_player();
    game_display_bullets();
  }
  tinygl_update();
}