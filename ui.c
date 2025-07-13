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
                              uint32_t y, uint32_t width, uint32_t height) {
  uint32_t color = 0xFFAA1100;
  if (hover_mouse(state->window_state.mouse_input, x, y, width, height)) {
    color = 0xFFEEEEEE;
  }
  ui_element elem = {x, y, x + width, y + width, color, false, NULL};
  return elem;
}

static void draw(struct client_state *state) {
  uint8_t SIZE_REC = 3;
  ui_element elements[SIZE_REC];

  ui_element header = create_header(state, 0, 0);
  elements[0] = header;
  ui_element other =
      create_checker_board(state, state->window_state.mouse_input->mouse_x,
                           state->window_state.mouse_input->mouse_y, 50, 60);
  elements[1] = other;
  ui_element square = create_rect(state, 80, 10, 60, 60);
  elements[2] = square;

  for (int i = 0; i < SIZE_REC; ++i) {
    ui_element element = elements[i];

    int window_width = state->window_state.width;
    for (int y = element.start_y, rel_y = 0; y < element.end_y; ++y, ++rel_y) {
      for (int x = element.start_x, rel_x = 0; x < element.end_x;
           ++x, ++rel_x) {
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
}
