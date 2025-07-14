CC := clang
CFLAGS := -Wall -g $(shell pkg-config --cflags wayland-client xkbcommon freetype2)
LIBS := $(shell pkg-config --libs wayland-client xkbcommon freetype2)

OUT := runme.out
SRC_DIR := src
BUILD_DIR := build

PROTO_SRC := $(SRC_DIR)/xdg-shell.c
PROTO_HDR := $(SRC_DIR)/xdg-shell.h

SRC := $(filter-out $(PROTO_SRC), $(wildcard $(SRC_DIR)/*.c)) $(PROTO_SRC)
OBJ := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC))
HEADERS := $(wildcard $(SRC_DIR)/*.h) $(PROTO_HDR)

.PHONY: build run debug clean

build: $(OUT)

$(OUT): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(PROTO_SRC)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(PROTO_SRC) $(PROTO_HDR): /usr/share/wayland-protocols/stable/xdg-shell/xdg-shell.xml
	wayland-scanner client-header $< $(PROTO_HDR)
	wayland-scanner private-code $< $(PROTO_SRC)

run: build
	./$(OUT)

debug: build
	WAYLAND_DEBUG=1 ./$(OUT)

clean:
	rm -f $(OUT) $(OBJ) $(PROTO_SRC) $(PROTO_HDR)
