#pragma once

#include "font.h"
#include "struct.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define  BACKGROUND_COLOR 0x00FFFFF1

typedef struct ui_element {
  uint32_t start_x;
  uint32_t start_y;
  uint32_t end_x;
  uint32_t end_y;
  uint32_t color;
  bool has_buffer;
  uint32_t *buffer;
} ui_element;

typedef struct ui_list {
  ui_element *elements;
  size_t size;
} ui_list;

bool hover_mouse(struct mouse_input *mouse, uint32_t x, uint32_t y,
                 uint32_t width, uint32_t height);

ui_element create_header(struct client_state *state, uint32_t x, uint32_t y);
ui_element create_checker_board(struct client_state *state, uint32_t x,
                                uint32_t y, uint32_t width, uint32_t height);
ui_element create_rect(struct client_state *state, uint32_t x, uint32_t y,
                       uint32_t width, uint32_t height, uint32_t color);

void draw(struct client_state *state);
