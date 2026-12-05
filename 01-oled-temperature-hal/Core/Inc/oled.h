#ifndef OLED_H
#define OLED_H

#include <stdint.h>

int  oled_init(void);
void oled_clear(void);
void oled_draw_string(uint8_t x, uint8_t y, const char *str);
int  oled_update(void);
int  oled_is_busy(void);

#endif
