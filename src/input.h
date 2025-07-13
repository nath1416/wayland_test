#pragma once

#include <stdint.h>
#include <wayland-client.h>
#include <xkbcommon/xkbcommon.h>

#define MOUSE_OFFSET 8

extern const struct wl_seat_listener wl_seat_listener;
extern const struct wl_pointer_listener wl_pointer_listener;
extern const struct wl_keyboard_listener wl_keyboard_listener;

