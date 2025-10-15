/** @file   game.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   06/10/2025
    @brief  Main game file for the shooter game.
            Sets up tasks for the game subsystems and starts main loop
*/

#include "game_config.h"
#include "game_display.h"
#include "game_logic.h"
#include "system.h"
#include "task.h"

/** Task function for game logic processing
    @param data unused parameter (required by task interface) */
static void game_logic_task(__unused__ void *data) {
  static bool init = false;
  if (!init) {
    game_logic_init();
    init = true;
  }
  game_logic_handle_input();
}

/** Task function for bullet movement updates
    @param data unused parameter (required by task interface) */
static void bullet_task(__unused__ void *data) { game_logic_update_bullets(); }

/** Task function for IR communication processing
    @param data unused parameter (required by task interface) */
static void communication_task(__unused__ void *data) {
  game_logic_handle_communications();
}

/** Task function for display rendering
    @param data unused parameter (required by task interface) */
static void display_task(__unused__ void *data) {
  static bool init = false;
  if (!init) {
    game_display_init(DISPLAY_TASK_RATE);
    init = true;
  }
  game_display_update();
}

/** Main function - entry point for the shooter game
    @return 0 on successful completion (never reached due to infinite loop) */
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
