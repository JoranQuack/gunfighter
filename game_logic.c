/** @file   game_logic.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Game logic module implementation for the shooter game.
            Central coordinator for all game systems including state management,
            input processing, bullet handling, communication, and score tracking
*/

#include "game_logic.h"
#include "bullet.h"
#include "end_screen.h"
#include "game_comms.h"
#include "game_config.h"
#include "game_display.h"
#include "led.h"
#include "navswitch.h"
#include "score_screen.h"
#include "start_screen.h"
#include <stdint.h>

/* Static game objects - all main game state is stored in this module */
static Player player;                /** The local player object */
static BulletManager bullet_manager; /** Manager for all bullets */
static GameState game_state;         /** Current game state */
static uint8_t my_score;             /** Local player's score */
static uint8_t opponent_score;       /** Opponent player's score */

void game_logic_init(void) {
  navswitch_init();
  game_comms_init();
  start_screen_init();
  player_init(&player);
  bullet_manager_init(&bullet_manager);
  game_state = Start;
  my_score = 0;
  opponent_score = 0;
}

void game_logic_handle_input(void) {
  // Only handle input during game state
  if (game_state == InGame) {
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
  } else if (game_state == Start) {
    // Handle start screen input
    start_screen_handle_input();
    if (start_screen_update()) {
      // Both players ready
      led_set(LED1, false);
      game_state = InGame;
      game_display_set_game();
    }
  } else if (game_state == ShowScores) {
    if (score_screen_update()) {
      // ready to continue
      if (game_logic_should_end_game()) {
        game_state = End;
        bool i_won = (my_score >= WINNING_SCORE);
        end_screen_init(i_won);
      } else {
        // Continue game
        game_state = InGame;
        game_display_set_game();
        player_init(&player);
        bullet_manager_init(&bullet_manager);
      }
    }
  } else if (game_state == End) {
    // Handle end screen input
    if (end_screen_handle_input()) {
      // Player wants to restart
      game_logic_restart_game();
    }
    end_screen_update();
  }
}

void game_logic_update_bullets(void) {
  // Only update bullets during game state
  if (game_state == InGame) {
    bullet_update_all(&bullet_manager);
  }
}

void game_logic_handle_bullet_hit(uint8_t y_position) {
  if (y_position == player_get_position(&player)) {
    // Hit detected
    game_state = ShowScores;
    opponent_score += POINTS_PER_HIT;
    game_comms_send(Hit, my_score);
    score_screen_init(my_score, false);
  }
}

void game_logic_handle_communications(void) {
  CommType type;
  uint8_t value;
  if (!game_comms_receive(&type, &value)) {
    return;
  }

  switch (type) {
  case BulletPos:
    if (game_state == InGame) {
      bullet_create_incoming(&bullet_manager, value);
    }
    break;
  case Hit:
    // I hit the opponent
    my_score += POINTS_PER_HIT;
    opponent_score = value;
    game_state = ShowScores;
    score_screen_init(my_score, true);
    break;
  default:
    // Ignore other communication types
    break;
  }
}

void game_logic_bullet_send(uint8_t y_position) {
  game_comms_send(BulletPos, y_position);
}

Player *game_logic_get_player(void) { return &player; }

BulletManager *game_logic_get_bullet_manager(void) { return &bullet_manager; }

GameState game_logic_get_state(void) { return game_state; }

uint8_t game_logic_get_score(void) { return my_score; }

uint8_t game_logic_get_opponent_score(void) { return opponent_score; }

bool game_logic_should_end_game(void) {
  return (my_score >= WINNING_SCORE || opponent_score >= WINNING_SCORE);
}

void game_logic_restart_game(void) {
  my_score = 0;
  opponent_score = 0;
  game_state = Start;
  player_init(&player);
  bullet_manager_init(&bullet_manager);
  start_screen_reset();
}