clean:
	rm -rf build

compile:
	mkdir build && cd build && cmake .. && cmake --build .

build:
	rm -rf build && mkdir build && cd build && cmake .. && cmake --build .
