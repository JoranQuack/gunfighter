/** @file   game.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   06/09/2025
    @brief  This file contains the main game logic for the shooter game.
*/

// #include "../fonts/font5x7_1.h"
// #include "ir_uart.h"
#include "navswitch.h"
#include "pacer.h"
#include "pio.h"
#include "system.h"
#include "task.h"
#include "tinygl.h"
#include <stdint.h>

/* polling rates (hz)  */
#define NAVSWITCH_TASK_RATE 100
#define DISPLAY_TASK_RATE 500
#define BULLET_TASK_RATE 50

typedef struct {
  uint8_t pos;
} Player;

typedef enum { IN, OUT } Direction;

typedef struct {
  uint8_t x;
  uint8_t y;
  Direction direction;
} Bullet;

static Bullet bullets[5];
static Player player;
static bool is_shooting;
static size_t num_bullets;

/** Define PIO pins driving LED matrix rows.  */
static const pio_t rows[] = {LEDMAT_ROW1_PIO, LEDMAT_ROW2_PIO, LEDMAT_ROW3_PIO,
                             LEDMAT_ROW4_PIO, LEDMAT_ROW5_PIO, LEDMAT_ROW6_PIO,
                             LEDMAT_ROW7_PIO};

/** Define PIO pins driving LED matrix columns.  */
static const pio_t cols[] = {LEDMAT_COL1_PIO, LEDMAT_COL2_PIO, LEDMAT_COL3_PIO,
                             LEDMAT_COL4_PIO, LEDMAT_COL5_PIO};

void display_start(void) {
  for (int i = 0; i < 7; i++) {
    pio_config_set(rows[i], PIO_OUTPUT_HIGH);
  }
  for (int i = 0; i < 5; i++) {
    pio_config_set(cols[i], PIO_OUTPUT_HIGH);
  }
}

void display_character(char character) {
  char buffer[2];
  buffer[0] = character;
  buffer[1] = '\0';
  tinygl_text(buffer);
}

static void display_player(Player player) {
  for (int i = 0; i < 5; i++) {
    pio_config_set(cols[i], PIO_OUTPUT_HIGH);
  }
  for (int i = 0; i < 7; i++) {
    if (i == player.pos) {
      pio_output_low(rows[i]);
    } else {
      pio_output_high(rows[i]);
    }
  }
  pio_config_set(cols[4], PIO_OUTPUT_LOW);
}

static void move_player(void) {
  if (navswitch_push_event_p(NAVSWITCH_NORTH) && player.pos > 0)
    player.pos--;

  if (navswitch_push_event_p(NAVSWITCH_SOUTH) && player.pos < 6)
    player.pos++;
}

static void new_bullet(void) {
  if (navswitch_push_event_p(NAVSWITCH_PUSH) && !is_shooting && num_bullets < 5) {
    is_shooting = true;
    Bullet new_bullet = {.x = 4, .y = player.pos, .direction = OUT};
    bullets[num_bullets] = new_bullet;
    num_bullets++;
  }
}

static void navswitch_task_init(void) {
  navswitch_init();
}

static void navswitch_task(__unused__ void *data) {
  navswitch_update();
  move_player();
  new_bullet();
}

static void bullet_task_init(void) {
  num_bullets = 0;
  is_shooting = false;
}

static void bullet_task(__unused__ void *data) {
  for (size_t i = 0; i < num_bullets; i++) {
    if (bullets[i].direction == OUT) {
      if (bullets[i].x > 0) {
        bullets[i].x--;
      } else {
        bullets[i].direction = IN;
      }
    } else {
      if (bullets[i].x < 4) {
        bullets[i].x++;
      } else {
        // Remove bullet from array
        for (size_t j = i; j < num_bullets - 1; j++) {
          bullets[j] = bullets[j + 1];
        }
        num_bullets--;
        is_shooting = false;
      }
    }
  }
}

static void display_task_init(void) {
  display_start();
}

static void display_task(__unused__ void *data) {
  // Clear display
  for (int i = 0; i < 7; i++) {
    pio_output_high(rows[i]);
  }
  for (int i = 0; i < 5; i++) {
    pio_output_high(cols[i]);
  }

  // player
  display_player(player);

  // bullets
  for (size_t i = 0; i < num_bullets; i++) {
    pio_output_low(rows[bullets[i].y]);
    pio_output_low(cols[bullets[i].x]);
  }
}

int main(void) {
  task_t tasks[] = {
    {.func = navswitch_task, .period = TASK_RATE / NAVSWITCH_TASK_RATE},
    {.func = bullet_task, .period = TASK_RATE / BULLET_TASK_RATE},
    {.func = display_task, .period = TASK_RATE / DISPLAY_TASK_RATE},
  };

  system_init();

  // start player in the middle
  player.pos = 3;

  // Initialize tasks
  navswitch_task_init();
  bullet_task_init();
  display_task_init();

  task_schedule(tasks, ARRAY_SIZE(tasks));
  return 0;
}
