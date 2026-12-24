BUILD_DIR := build

.PHONY: all configure build test run clean

all: build

configure:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

build: configure
	cmake --build $(BUILD_DIR)

test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure

run: build
	./$(BUILD_DIR)/chip8

clean:
	rm -rf $(BUILD_DIR)
