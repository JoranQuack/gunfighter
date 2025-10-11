/** @file   player.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Player module implementation for the shooter game.
*/

#include "player.h"

#define PLAYER_MIN_POS 0
#define PLAYER_MAX_POS 6
#define PLAYER_START_POS 3

void player_init(Player *player) {
  if (player) {
    player->pos = PLAYER_START_POS;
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