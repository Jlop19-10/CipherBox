.PHONY: all run libro test clean

all:
	cmake -S . -B build
	cmake --build build

run: all
	./build/Traductor

libro: all
	./build/Libro

test: all
	./build/test_formato
	./build/test_cripto

clean:
	rm -rf build
