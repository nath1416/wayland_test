

build:
	gcc *.c -l wayland-client -lxkbcommon -o runme.out

run: build
	./runme.out

debug: build
	WAYLAND_DEBUG=1 ./runme.out
	

clean:
	rm runme.out