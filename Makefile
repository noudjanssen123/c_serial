
BUILD := build


FLAGS := \
	-Wall \
	-Wpedantic \
	-Wextra

make: $(BUILD)
	gcc -Isrc src/cserial_linux.c example/main.c -o build/example

$(BUILD):
	mkdir -p build

clean:
	rm -rf build