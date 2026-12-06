.PHONY: build run clean

build:
	cmake -B build -S .
	cmake --build build

run: build
	./build/game

clean:
	rm -rf build