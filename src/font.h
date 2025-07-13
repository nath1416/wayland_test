#pragma once

#include "ft2build.h"
#include FT_FREETYPE_H

FT_Bitmap *create_grayscale_blank_bitmap(int, int);
FT_Bitmap *get_string_bitmap(const char *, int);