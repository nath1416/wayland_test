#include "font.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include FT_FREETYPE_H

// Helper function: create a blank bitmap with given width and height
FT_Bitmap *create_blank_bitmap(int width, int height) {
  FT_Bitmap *bmp = malloc(sizeof(FT_Bitmap));
  if (!bmp)
    return NULL;

  memset(bmp, 0, sizeof(FT_Bitmap));
  bmp->width = width;
  bmp->rows = height;
  bmp->pixel_mode = FT_PIXEL_MODE_GRAY; // grayscale 8-bit per pixel
  bmp->pitch = width; // pitch = number of bytes per row, since 8-bit grayscale
                      // = 1 byte per pixel

  bmp->buffer = malloc(width * height);
  if (!bmp->buffer) {
    free(bmp);
    return NULL;
  }
  memset(bmp->buffer, 0, width * height); // blank buffer
  return bmp;
}

// Render a full string into one bitmap (grayscale 8-bit)
FT_Bitmap *get_string_bitmap(const char *str, int font_size) {
  if (!str)
    return NULL;

  FT_Library ft;
  FT_Face face;
  FT_Error error;

  error = FT_Init_FreeType(&ft);
  if (error) {
    fprintf(stderr, "Could not initialize FreeType Library\n");
    return NULL;
  }

  error = FT_New_Face(ft, "/usr/share/fonts/TTF/DejaVuSans.ttf", 0, &face);
  if (error == FT_Err_Unknown_File_Format) {
    fprintf(stderr, "Unsupported font format\n");
    FT_Done_FreeType(ft);
    return NULL;
  } else if (error) {
    fprintf(stderr, "Failed to load font\n");
    FT_Done_FreeType(ft);
    return NULL;
  }

  // Set font size in pixels (height)
  error = FT_Set_Pixel_Sizes(face, 0, font_size);
  if (error) {
    fprintf(stderr, "Failed to set pixel size\n");
    FT_Done_Face(face);
    FT_Done_FreeType(ft);
    return NULL;
  }

  // First pass: calculate total width and max height of string bitmap
  int total_width = 0;
  int max_top = 0;
  int max_bottom = 0;

  for (size_t i = 0; i < strlen(str); i++) {
    FT_UInt glyph_index = FT_Get_Char_Index(face, (FT_ULong)str[i]);
    error = FT_Load_Glyph(face, glyph_index, FT_LOAD_DEFAULT);
    if (error) {
      fprintf(stderr, "Failed to load glyph for '%c'\n", str[i]);
      continue; // skip this glyph
    }
    error = FT_Render_Glyph(face->glyph, FT_RENDER_MODE_NORMAL);
    if (error) {
      fprintf(stderr, "Failed to render glyph for '%c'\n", str[i]);
      continue; // skip
    }

    FT_GlyphSlot g = face->glyph;

    // Accumulate width by advance.x (fixed point 26.6, so shift by 6 to get
    // pixels)
    total_width += g->advance.x >> 6;

    // Track max height above and below baseline (top bearing and glyph height -
    // top bearing)
    if (g->bitmap_top > max_top)
      max_top = g->bitmap_top;
    int glyph_bottom = g->bitmap.rows - g->bitmap_top;
    if (glyph_bottom > max_bottom)
      max_bottom = glyph_bottom;
  }

  int total_height = max_top + max_bottom;

  if (total_width == 0 || total_height == 0) {
    fprintf(stderr, "Empty or invalid string\n");
    FT_Done_Face(face);
    FT_Done_FreeType(ft);
    return NULL;
  }

  // Create blank bitmap to hold full string
  FT_Bitmap *string_bitmap = create_blank_bitmap(total_width, total_height);
  if (!string_bitmap) {
    fprintf(stderr, "Failed to allocate string bitmap\n");
    FT_Done_Face(face);
    FT_Done_FreeType(ft);
    return NULL;
  }

  // Second pass: render and copy each glyph bitmap into string bitmap buffer
  int pen_x = 0;
  for (size_t i = 0; i < strlen(str); i++) {
    FT_UInt glyph_index = FT_Get_Char_Index(face, (FT_ULong)str[i]);
    error = FT_Load_Glyph(face, glyph_index, FT_LOAD_DEFAULT);
    if (error) {
      fprintf(stderr, "Failed to load glyph for '%c'\n", str[i]);
      continue;
    }
    error = FT_Render_Glyph(face->glyph, FT_RENDER_MODE_NORMAL);
    if (error) {
      fprintf(stderr, "Failed to render glyph for '%c'\n", str[i]);
      continue;
    }

    FT_GlyphSlot g = face->glyph;
    FT_Bitmap *bmp = &g->bitmap;

    // Position to start drawing this glyph bitmap
    // x: pen_x + bitmap_left
    // y: max_top - bitmap_top (to align baseline)
    int x_offset = pen_x + g->bitmap_left;
    int y_offset = max_top - g->bitmap_top;

    // Copy glyph bitmap buffer to string bitmap buffer
    for (int row = 0; row < bmp->rows; row++) {
      for (int col = 0; col < bmp->width; col++) {
        int x = x_offset + col;
        int y = y_offset + row;
        if (x >= 0 && x < string_bitmap->width && y >= 0 &&
            y < string_bitmap->rows) {
          // Blend the glyph pixel into the buffer (simple overwrite, or you can
          // blend) Glyph bitmaps are 8-bit grayscale values
          unsigned char glyph_pixel = bmp->buffer[row * bmp->pitch + col];
          unsigned char *dest_pixel =
              &string_bitmap->buffer[y * string_bitmap->pitch + x];
          // Simple max blend to handle overlapping glyphs if any
          if (glyph_pixel > *dest_pixel)
            *dest_pixel = glyph_pixel;
        }
      }
    }

    // Move pen by advance
    pen_x += g->advance.x >> 6;
  }

  // Cleanup
  FT_Done_Face(face);
  FT_Done_FreeType(ft);

  return string_bitmap;
}
