
BUILD := build

make: $(BUILD)
	gcc -Isrc src/serial.c example/main.c -o build/example

$(BUILD):
	mkdir -p build

clean:
	rm -rf build