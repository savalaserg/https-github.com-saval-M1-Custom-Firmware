.PHONY: all setup build clean

all: build

build:
	cmake -G "Unix Makefiles" -B build -DCMAKE_BUILD_TYPE=Release
	cmake --build build

clean:
	rm -rf build artifacts
