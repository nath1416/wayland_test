#pragma once
#include "struct.h"
#include <asm-generic/errno-base.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wayland-util.h>

typedef struct ui_element {
  int32_t start_x;
  int32_t start_y;
  int32_t end_x;
  int32_t end_y;
  uint32_t color;
  bool has_buffer;
  uint32_t *buffer;
} ui_element;

typedef struct ui_list {
  ui_element *elements;
  size_t size;
} ui_list;

static bool hover_mouse(struct mouse_input *mouse, uint32_t x, uint32_t y,
                        uint32_t width, uint32_t height) {
  if (!mouse)
    return false;

  return (mouse->mouse_x >= x && mouse->mouse_x < x + width &&
          mouse->mouse_y >= y && mouse->mouse_y < y + height);
}

static ui_element create_header(struct client_state *state, uint32_t x,
                                uint32_t y) {
  int width = state->window_state.width;
  struct ui_element cords = {x, y, width, y + 20, 0xFF666666, false, NULL};
  return cords;
}

static ui_element create_checker_board(struct client_state *state, uint32_t x,
                                       uint32_t y, uint32_t width,
                                       uint32_t height) {
  int size = width * height;
  uint32_t *buffer = (uint32_t *)malloc(size * sizeof(uint32_t));

  int offset = (int)state->offset % 32;
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      if (((x + offset) + (y + offset) / 8 * 8) % 16 < 8)
        buffer[y * width + x] = 0xFF666666;
      else
        buffer[y * width + x] = 0xFFEEEEEE;
    }
  }

  ui_element elem = {x, y, x + width, y + height, 0x0, true, buffer};
  return elem;
}

static ui_element create_rect(struct client_state *state, uint32_t x,
                              uint32_t y, uint32_t width, uint32_t height,
                              uint32_t color) {
  ui_element elem = {x, y, x + width, y + height, color, false, NULL};
  return elem;
}

static void draw(struct client_state *state) {

  uint8_t SIZE_ELEMENTS = 3;
  ui_list list;
  list.size = SIZE_ELEMENTS;
  list.elements = malloc(sizeof(ui_element) * list.size);

  ui_element background = create_rect(state, 0, 0, state->window_state.width, state->window_state.height,0xFFEEEEEE);
  list.elements[0] = background;
  ui_element header = create_header(state, 0, 0);
  list.elements[1] = header;
  ui_element other =
      create_checker_board(state, state->window_state.mouse_input->mouse_x,
                           state->window_state.mouse_input->mouse_y, 50, 60);
  list.elements[2] = other;

  for (int i = 0; i < SIZE_ELEMENTS; ++i) {
    ui_element element = list.elements[i];

    int window_width = state->window_state.width;
    int window_height = state->window_state.height;
    for (int y = element.start_y, rel_y = 0; y < element.end_y; ++y, ++rel_y) {
      if (y < 0 || y >= window_height)
        continue;
      for (int x = element.start_x, rel_x = 0; x < element.end_x;
           ++x, ++rel_x) {
        if (x < 0 || x >= window_width)
          continue;
        int pixel_index = y * window_width + x;
        if (element.has_buffer) {
          state->pixels[pixel_index] =
              element.buffer[rel_y * (element.end_x - element.start_x) + rel_x];
        } else {
          state->pixels[pixel_index] = element.color;
        }
      }
    }
    if (element.has_buffer && element.buffer != NULL)
      free(element.buffer);
  }
  free(list.elements);
}
