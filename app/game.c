/*
Joran Le Quellec - jle209

*/

#include "../fonts/font5x7_1.h"
#include "pacer.h"
#include "system.h"
#include "tinygl.h"

#define PACER_RATE 500
#define MESSAGE_RATE 20

int main(void) {
  system_init();

  tinygl_init(PACER_RATE);
  tinygl_font_set(&font5x7_1);
  tinygl_text_speed_set(MESSAGE_RATE);
  tinygl_text_mode_set(TINYGL_TEXT_MODE_SCROLL);

  /* TODO: Set the message using tinygl_text().  */
  tinygl_text(" HELLO WORLD");

  pacer_init(PACER_RATE);

  while (1) {
    pacer_wait();

    tinygl_update();
  }
  return 0;
}
