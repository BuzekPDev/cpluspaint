all: build clear run

build:
	@cmake --build build

run:
	@cd build && ./program
	@printf "\n"

clear:
	@clear

.PHONY: build clear run
