#include "font.h"
#include <unistd.h>
#include FT_FREETYPE_H

FT_Bitmap *get_bit_map(char car) {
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

  FT_UInt glyph_index = FT_Get_Char_Index(face, car);
  error = FT_Load_Glyph(face, glyph_index, FT_LOAD_DEFAULT);
  if (error) {
    fprintf(stderr, "Failed to load glyph\n");
    FT_Done_Face(face);
    FT_Done_FreeType(ft);
    return NULL;
  }

  error = FT_Render_Glyph(face->glyph, FT_RENDER_MODE_NORMAL);
  if (error) {
    fprintf(stderr, "Failed to render glyph\n");
    FT_Done_Face(face);
    FT_Done_FreeType(ft);
    return NULL;
  }

  FT_Bitmap *bitmap = &face->glyph->bitmap;
  return bitmap;
}