/** @file   player.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Player module implementation for the shooter game.
            Manages player position within screen boundaries, movement controls,
            and shooting cooldown timing to prevent rapid fire.
*/

#include "player.h"
#include "game_config.h"

void player_init(Player *player) {
  if (player) {
    player->pos = PLAYER_START_POS;
    player->shoot_cooldown_timer = 0;
  }
}

void player_move_up(Player *player) {
  if (player && player->pos > PLAYER_MIN_POS) {
    player->pos--;
  }
}

void player_move_down(Player *player) {
  if (player && player->pos < PLAYER_MAX_POS) {
    player->pos++;
  }
}

uint8_t player_get_position(const Player *player) {
  return player ? player->pos : 0;
}

void player_update_timers(Player *player) {
  if (player && player->shoot_cooldown_timer > 0) {
    player->shoot_cooldown_timer--;
  }
}

bool player_can_shoot(const Player *player) {
  return player && player->shoot_cooldown_timer == 0;
}

void player_set_shoot_cooldown(Player *player) {
  if (player) {
    player->shoot_cooldown_timer = PLAYER_SHOOT_COOLDOWN_TICKS;
  }
}