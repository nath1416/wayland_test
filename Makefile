CC := clang
CFLAGS := -Wall -g $(shell pkg-config --cflags wayland-client xkbcommon freetype2)
LIBS := $(shell pkg-config --libs wayland-client xkbcommon freetype2)

OUT := runme.out
SRC_DIR := src
BUILD_DIR := build
SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC))
HEADERS := $(wildcard $(SRC_DIR)/*.h)

.PHONY: build run debug clean

build: $(OUT)

# Link step
$(OUT): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

# Compile each .c file to .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

run: build
	./$(OUT)

debug: build
	WAYLAND_DEBUG=1 ./$(OUT)

clean:
	rm -f $(OUT) $(OBJ)
