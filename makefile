all: build clear run

build:
	@cmake --build build

run:
	@cd build && ./program && cd ../
	@printf "\n"

clear:
	@clear

make install-dependencies:
	sudo apt install libsdl2-dev


.PHONY: build clear run
