
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <wayland-client-protocol.h>
#include <wayland-util.h>

struct mouse_input {
  uint32_t enter_mouse_x;
  uint32_t enter_mouse_y;
  uint32_t mouse_x;
  uint32_t mouse_y;
};

struct window {
  struct mouse_input *mouse_input;
  bool run;
  uint32_t width;
  uint32_t height;
};

struct client_state {

  struct wl_display *wl_display;
  struct wl_registry *wl_registry;
  struct wl_shm *wl_shm;
  struct wl_seat *wl_seat;
  struct wl_compositor *wl_compositor;
  struct xdg_wm_base *xdg_wm_base;

  struct wl_surface *wl_surface;
  struct wl_region *wl_region;
  struct xdg_surface *xdg_surface;
  struct xdg_toplevel *xdg_toplevel;
  struct wl_pointer *wl_pointer;
  struct wl_keyboard *wl_keyboard;

  float offset;
  uint32_t last_frame;
  struct window window_state;
  uint32_t *pixels;
};