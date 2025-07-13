#include "struct.h"
#include <stdio.h>
#include <wayland-client-protocol.h>
#include <wayland-client.h>
#include <xkbcommon/xkbcommon.h>

static void wl_seat_capabilities(void *data, struct wl_seat *wl_seat,
                                 uint32_t capabilities) {
  struct client_state *state = data;
}

static void wl_seat_name(void *data, struct wl_seat *wl_seat,
                         const char *name) {
  fprintf(stderr, "seat name: %s\n", name);
}

static const struct wl_seat_listener wl_seat_listener = {
    .capabilities = wl_seat_capabilities,
    .name = wl_seat_name,
};

static void enter(void *data, struct wl_pointer *wl_pointer, uint32_t serial,
                  struct wl_surface *surface, wl_fixed_t surface_x,
                  wl_fixed_t surface_y) {
  struct client_state *state = data;
  state->window_state.mouse_input->enter_mouse_x =
      wl_fixed_to_double(surface_x);
  state->window_state.mouse_input->enter_mouse_y =
      wl_fixed_to_double(surface_y);
}

static void leave(void *data, struct wl_pointer *wl_pointer, uint32_t serial,
                  struct wl_surface *surface) {}

static void motion(void *data, struct wl_pointer *wl_pointer, uint32_t time,
                   wl_fixed_t surface_x, wl_fixed_t surface_y) {
  struct client_state *state = data;
  state->window_state.mouse_input->mouse_x = wl_fixed_to_double(surface_x);
  state->window_state.mouse_input->mouse_y = wl_fixed_to_double(surface_y);

  //   printf("mouse_x %f, ", state->window_state.mouse_input->mouse_x);
  //   printf("mouse_y %f\n", state->window_state.mouse_input->mouse_y);
}

static void button(void *data, struct wl_pointer *wl_pointer, uint32_t serial,
                   uint32_t time, uint32_t button, uint32_t state) {
  printf("Click, %d\n", button);
}

static void axis(void *data, struct wl_pointer *wl_pointer, uint32_t time,
                 uint32_t axis, wl_fixed_t value) {}

static void frame(void *data, struct wl_pointer *wl_pointer) {}

static const struct wl_pointer_listener wl_pointer_listener = {
    .enter = enter,
    .leave = leave,
    .motion = motion,
    .button = button,
    .axis = axis,
    .frame = frame,
};

static void keymap(void *data, struct wl_keyboard *wl_keyboard, uint32_t format,
                   int32_t fd, uint32_t size) {}

static void keyboard_enter(void *data, struct wl_keyboard *wl_keyboard,
                           uint32_t serial, struct wl_surface *surface,
                           struct wl_array *keys) {}

static void keyboard_leave(void *data, struct wl_keyboard *wl_keyboard,
                           uint32_t serial, struct wl_surface *surface) {}

static void key(void *data, struct wl_keyboard *wl_keyboard, uint32_t serial,
                uint32_t time, uint32_t key, uint32_t state) {
  printf("key: %i\n", key);
}

static void modifiers(void *data, struct wl_keyboard *wl_keyboard,
                      uint32_t serial, uint32_t mods_depressed,
                      uint32_t mods_latched, uint32_t mods_locked,
                      uint32_t group) {}

static void repeat_info(void *data, struct wl_keyboard *wl_keyboard,
                        int32_t rate, int32_t delay) {}

static const struct wl_keyboard_listener wl_keyboard_listener = {
    .keymap = keymap,
    .enter = keyboard_enter,
    .leave = keyboard_leave,
    .key = key,
    .modifiers = modifiers,
    .repeat_info = repeat_info,
};