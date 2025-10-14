/** @file   game.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   06/10/2025
    @brief  Main game file for the shooter game.
*/

#include "game_display.h"
#include "game_logic.h"
#include "system.h"
#include "task.h"

/* polling rates (hz)  */
#define GAME_LOGIC_TASK_RATE 100
#define DISPLAY_TASK_RATE 500
#define BULLET_TASK_RATE 25
#define COMMUNICATION_TASK_RATE 100

static void game_logic_task(__unused__ void *data) {
  static bool init = false;
  if (!init) {
    game_logic_init();
    init = true;
  }
  game_logic_handle_input();
}

static void bullet_task(__unused__ void *data) { game_logic_update_bullets(); }

static void communication_task(__unused__ void *data) {
  game_logic_handle_communications();
}

static void display_task(__unused__ void *data) {
  GameState state = game_logic_get_state();

  static bool init = false;
  if (!init) {
    game_display_init(DISPLAY_TASK_RATE);
    init = true;
  }

  if (state == InGame) {
    // Normal game display
    game_display_update(game_logic_get_player(),
                        game_logic_get_bullet_manager());
  }
  // Start and ShowScores states handle own display updates
}

int main(void) {
  task_t tasks[] = {
      {.func = game_logic_task, .period = TASK_RATE / GAME_LOGIC_TASK_RATE},
      {.func = bullet_task, .period = TASK_RATE / BULLET_TASK_RATE},
      {.func = communication_task,
       .period = TASK_RATE / COMMUNICATION_TASK_RATE},
      {.func = display_task, .period = TASK_RATE / DISPLAY_TASK_RATE},
  };

  system_init();
  task_schedule(tasks, ARRAY_SIZE(tasks));
  return 0;
}
