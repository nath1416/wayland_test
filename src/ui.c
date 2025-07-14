#include "ui.h"
#include "font.h"
#include "freetype/ftimage.h"
#include "struct.h"
#include <asm-generic/errno-base.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <wayland-util.h>

uint32_t *convert_ft_bitmap_to_xrgb8888(FT_Bitmap *bitmap) {
  int width = bitmap->width;
  int height = bitmap->rows;
  int pitch = bitmap->pitch;
  unsigned char *buffer = bitmap->buffer;

  uint8_t R_target = 255;
  uint8_t G_target = 100;
  uint8_t B_target = 50;

  uint32_t *out_buffer = malloc(height * width * sizeof(uint32_t));

  if (bitmap->pixel_mode == FT_PIXEL_MODE_GRAY) {

    for (int y = 0; y < height; y++) {
      unsigned char *row = buffer + y * pitch;
      for (int x = 0; x < width; x++) {
        unsigned char gray = row[x];

        uint8_t r = (uint8_t)(gray * (R_target / 255.0f));
        uint8_t g = (uint8_t)(gray * (G_target / 255.0f));
        uint8_t b = (uint8_t)(gray * (B_target / 255.0f));

        uint32_t pixel = (0xFF << 24) | (r << 16) | (g << 8) | b;
        out_buffer[y * width + x] = pixel;
      }
    }
  } else if (bitmap->pixel_mode == FT_PIXEL_MODE_MONO) {
    for (int y = 0; y < height; y++) {
      unsigned char *row = buffer + y * pitch;
      for (int x = 0; x < width; x++) {
        unsigned char byte = row[x / 8];
        int bit = 7 - (x % 8);
        int pixel_on = (byte >> bit) & 1;
        uint32_t pixel = pixel_on ? 0x00FFFFFF : 0x00000000;
        out_buffer[y * width + x] = pixel;
      }
    }
  } else {
    printf("Oups\n");
  }

  free(bitmap->buffer);
  free(bitmap);
  return out_buffer;
}

bool hover_mouse(struct mouse_input *mouse, uint32_t x, uint32_t y,
                 uint32_t width, uint32_t height) {
  if (!mouse)
    return false;

  return (mouse->mouse_x >= x && mouse->mouse_x < x + width &&
          mouse->mouse_y >= y && mouse->mouse_y < y + height);
}

ui_element create_header(struct client_state *state, uint32_t x, uint32_t y) {
  int width = state->window_state.width;
  struct ui_element cords = {x, y, width, y + 20, 0xFF666666, false, NULL};
  return cords;
}

ui_element create_char(struct client_state *state, uint32_t x, uint32_t y,
                       FT_Bitmap *map) {
  // map.buffer
  struct ui_element character = {x,
                                 y,
                                 x + map->width,
                                 y + map->rows,
                                 0x0,
                                 true,
                                 convert_ft_bitmap_to_xrgb8888(map)};
  return character;
}

ui_element create_checker_board(struct client_state *state, uint32_t x,
                                uint32_t y, uint32_t width, uint32_t height) {
  int size = width * height;
  uint32_t *buffer = (uint32_t *)malloc(size * sizeof(uint32_t));

  int offset = (int)state->offset % 32;
  for (unsigned int y = 0; y < height; ++y) {
    for (unsigned int x = 0; x < width; ++x) {
      if (((x + offset) + (y + offset) / 8 * 8) % 16 < 8)
        buffer[y * width + x] = 0xFF666666;
      else
        buffer[y * width + x] = 0xFFEEEEEE;
    }
  }

  ui_element elem = {x, y, x + width, y + height, 0x0, true, buffer};
  return elem;
}

ui_element create_rect(struct client_state *state, uint32_t x, uint32_t y,
                       uint32_t width, uint32_t height, uint32_t color) {
  ui_element elem = {x, y, x + width, y + height, color, false, NULL};
  return elem;
}

void apply_color(uint32_t *pixels, uint32_t pixel_index, uint32_t new_pixel) {
  if (new_pixel == 0){
    return;
  }

  pixels[pixel_index] = new_pixel;
}

void draw(struct client_state *state) {

  uint8_t SIZE_ELEMENTS = 4;
  ui_list list;
  list.size = SIZE_ELEMENTS;
  list.elements = malloc(sizeof(ui_element) * list.size);

  ui_element background = create_rect(state, 0, 0, state->window_state.width,
                                      state->window_state.height, BACKGROUND_COLOR);
  list.elements[0] = background;
  ui_element header = create_header(state, 0, 0);
  list.elements[1] = header;
  ui_element other =
      create_checker_board(state, state->window_state.mouse_input->mouse_x,
                           state->window_state.mouse_input->mouse_y, 50, 60);
  list.elements[2] = other;

  ui_element character =
      create_char(state, 100, 200, get_string_bitmap("Hello world", 100));
  list.elements[3] = character;

  for (int i = 0; i < SIZE_ELEMENTS; ++i) {
    ui_element element = list.elements[i];

    unsigned int window_width = state->window_state.width;
    unsigned int window_height = state->window_state.height;
    for (unsigned int y = element.start_y, rel_y = 0; y < element.end_y;
         ++y, ++rel_y) {
      if (y < 0 || y >= window_height)
        continue;
      for (unsigned int x = element.start_x, rel_x = 0; x < element.end_x;
           ++x, ++rel_x) {
        if (x < 0 || x >= window_width)
          continue;
        uint32_t pixel_index = y * window_width + x;
        if (element.has_buffer) {
          uint32_t new_color =
              element.buffer[rel_y * (element.end_x - element.start_x) + rel_x];
          apply_color(state->pixels, pixel_index, new_color);
        } else {
          // state->pixels[pixel_index] = element.color;
          apply_color(state->pixels, pixel_index, element.color);

        }
      }
    }
    if (element.has_buffer && element.buffer != NULL)
      free(element.buffer);
  }
  free(list.elements);
}
