#include "./xdg-shell-client-protocol.h"
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <syscall.h>
#include <unistd.h>
#include <wayland-client-protocol.h>
#include <wayland-client.h>

struct wl_compositor *compositor;
struct wl_shm *shm;
struct xdg_wm_base *xdg_wm_base;

void surface_enter_handler(void *data, struct wl_surface *surface,
                           struct wl_output *output) {
  printf("enter\n");
}
void surface_leave_handler(void *data, struct wl_surface *surface,
                           struct wl_output *output) {
  printf("leave\n");
}

void registry_global_handler(void *data, struct wl_registry *registry,
                             uint32_t name, const char *interface,
                             uint32_t version) {
  if (strcmp(interface, wl_compositor_interface.name) == 0) {
    compositor = wl_registry_bind(registry, name, &wl_compositor_interface, 4);
    printf("Got wl_comp\n");

  } else if (strcmp(interface, wl_shm_interface.name) == 0) {
    printf("Got wl_shm\n");
    shm = wl_registry_bind(registry, name, &wl_shm_interface, 1);
  } else if (strcmp(interface, "xdg_wm_base") == 0) {
    printf("Got xdg_wm_base\n");
    xdg_wm_base = wl_registry_bind(registry, name, &xdg_wm_base_interface, 3);
  }
}
void registry_global_remove_handler(void *data, struct wl_registry *registry,
                                    uint32_t name) {}

const struct wl_registry_listener registry_listener = {
    .global = registry_global_handler,
    .global_remove = registry_global_remove_handler};

void create_buffer() {
  // int size = 200 * 200 * 4; // bytes, explained below
  int width = 200;
  int height = 200;
  int stride = width * 4;
  int size = stride * height; // bytes
  int index = 0;
  int offset = height * stride * index;

  int fd = syscall(SYS_memfd_create, "buffer", 0);
  ftruncate(fd, size);

  unsigned char *data =
      mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

  uint32_t *pixels = (uint32_t *)&data[0];
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      if ((x + y / 8 * 8) % 16 < 8) {
        pixels[y * width + x] = 0xFF666666;
      } else {
        pixels[y * width + x] = 0xFFEEEEEE;
      }
    }
  }

  struct wl_shm_pool *pool = wl_shm_create_pool(shm, fd, size);
  struct wl_buffer *buffer = wl_shm_pool_create_buffer(
      pool, offset, width, height, stride, WL_SHM_FORMAT_XRGB8888);

  struct wl_surface *surface = wl_compositor_create_surface(compositor);
  struct xdg_surface *xdg_surface =
      xdg_wm_base_get_xdg_surface(xdg_wm_base, surface);

  struct xdg_toplevel *xdg_toplevel = xdg_surface_get_toplevel(xdg_surface);

  // buffer

  xdg_toplevel_set_title(xdg_toplevel, "My App");
  wl_surface_attach(surface, buffer, 0, 0);
  wl_surface_commit(surface);
}
void handle_ping(void *data, struct xdg_wm_base *xdg_wm_base, uint32_t serial) {
  xdg_wm_base_pong(xdg_wm_base, serial);
}

struct xdg_wm_base_listener wm_base_listener = {
    .ping = handle_ping,
};
int main(void) {
  struct wl_display *display = wl_display_connect(NULL);
  struct wl_registry *registry = wl_display_get_registry(display);
  wl_registry_add_listener(registry, &registry_listener, NULL);

  // wait for the "initial" set of globals to appear
  wl_display_roundtrip(display);
  xdg_wm_base_add_listener(xdg_wm_base, &wm_base_listener, NULL);

  // all our objects should be ready!
  if (!compositor && !shm && xdg_wm_base) {
    printf("Some required globals unavailable\n");
    return 1;
  }
  create_buffer();

  while (1) {
    wl_display_dispatch(display);
  }
}