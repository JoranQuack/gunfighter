/** @file   game_display.c
    @author Joran Le Quellec (jle209)
    @author Aiswarya Subash  (asu106)
    @date   11/10/2025
    @brief  Display module implementation for the shooter game.
*/

#include "game_display.h"
#include "pio.h"

/** Define PIO pins driving LED matrix rows.  */
static const pio_t rows[] = {LEDMAT_ROW1_PIO, LEDMAT_ROW2_PIO, LEDMAT_ROW3_PIO,
                             LEDMAT_ROW4_PIO, LEDMAT_ROW5_PIO, LEDMAT_ROW6_PIO,
                             LEDMAT_ROW7_PIO};

/** Define PIO pins driving LED matrix columns.  */
static const pio_t cols[] = {LEDMAT_COL1_PIO, LEDMAT_COL2_PIO, LEDMAT_COL3_PIO,
                             LEDMAT_COL4_PIO, LEDMAT_COL5_PIO};

/* Define number of rows and cols based on the above declarations */
#define NUM_ROWS (sizeof(rows) / sizeof(rows[0]))
#define NUM_COLS (sizeof(cols) / sizeof(cols[0]))

void game_display_init(void) {
  for (size_t i = 0; i < NUM_ROWS; i++) {
    pio_config_set(rows[i], PIO_OUTPUT_HIGH);
  }
  for (size_t i = 0; i < NUM_COLS; i++) {
    pio_config_set(cols[i], PIO_OUTPUT_HIGH);
  }
}

void game_display_clear(void) {
  for (size_t i = 0; i < NUM_ROWS; i++) {
    pio_output_high(rows[i]);
  }
  for (size_t i = 0; i < NUM_COLS; i++) {
    pio_output_high(cols[i]);
  }
}

void game_display_player(const Player *player) {
  if (!player) {
    return;
  }

  uint8_t pos = player_get_position(player);

  // cols all high
  for (size_t i = 0; i < NUM_COLS; i++) {
    pio_config_set(cols[i], PIO_OUTPUT_HIGH);
  }

  // rows all high except player pos
  for (size_t i = 0; i < NUM_ROWS; i++) {
    if (i == pos) {
      pio_output_low(rows[i]);
    } else {
      pio_output_high(rows[i]);
    }
  }

  // light up "player column" where the player stays
  pio_config_set(cols[NUM_COLS - 1], PIO_OUTPUT_LOW);
}

void game_display_bullets(const BulletManager *manager) {
  if (!manager) {
    return;
  }

  size_t bullet_count = bullet_get_count(manager);
  for (size_t i = 0; i < bullet_count; i++) {
    const Bullet *bullet = bullet_get(manager, i);
    if (bullet && bullet->x < NUM_COLS && bullet->y < NUM_ROWS) {
      pio_output_low(rows[bullet->y]);
      pio_output_low(cols[bullet->x]);
    }
  }
}

void game_display_update(const Player *player, const BulletManager *manager) {
  game_display_clear();
  game_display_player(player);
  game_display_bullets(manager);
}