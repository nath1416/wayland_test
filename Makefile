

build:
	gcc *.c -l wayland-client -o runme.out

run: build
	./runme.out

clean:
	rm runme.out