/** @file   game_logic.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Game logic module implementation for the shooter game.
*/

#include "game_logic.h"
#include "game_comms.h"
#include "navswitch.h"

// Static game objects are stored in this module!
static Player player;
static BulletManager bullet_manager;

void game_logic_init(void) {
  navswitch_init();
  game_comms_init();
  player_init(&player);
  bullet_manager_init(&bullet_manager);
}

void game_logic_handle_input(void) {
  navswitch_update();
  player_update_timers(&player);

  // player movement
  if (navswitch_push_event_p(NAVSWITCH_NORTH)) {
    player_move_up(&player);
  }
  if (navswitch_push_event_p(NAVSWITCH_SOUTH)) {
    player_move_down(&player);
  }

  // shooting
  if (navswitch_push_event_p(NAVSWITCH_PUSH)) {
    if (player_can_shoot(&player)) {
      if (bullet_create(&bullet_manager, player_get_position(&player))) {
        player_set_shoot_cooldown(&player);
      }
    }
  }
}

void game_logic_update_bullets(void) { bullet_update_all(&bullet_manager); }

void game_logic_handle_bullet_hit(uint8_t y_position) {
  if (y_position == player_get_position(&player)) {
    // Hit detected
    player_init(&player); // TODO: Update score, for now just reset player
  }
}

void game_logic_handle_communications(void) {
  uint8_t received_y_position;
  if (game_comms_receive_bullet(&received_y_position)) {
    bullet_create_incoming(&bullet_manager, received_y_position);
  }
}

void game_logic_bullet_send(uint8_t y_position) {
  game_comms_send_bullet(y_position);
}

Player *game_logic_get_player(void) { return &player; }

BulletManager *game_logic_get_bullet_manager(void) { return &bullet_manager; }