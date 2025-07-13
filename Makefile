CC := clang
CFLAGS := -Wall -g $(shell pkg-config --cflags wayland-client xkbcommon)
LIBS := $(shell pkg-config --libs wayland-client xkbcommon)

OUT := runme.out
SRC_DIR := src
SRC := $(wildcard $(SRC_DIR)/*.c)
HEADERS := $(wildcard $(SRC_DIR)/*.h)

.PHONY: build run debug clean


build: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) -o $(OUT) $(SRC) $(LIBS)

run: build
	./$(OUT)

debug: build
	WAYLAND_DEBUG=1 ./$(OUT)

clean:
	rm -f $(OUT)
