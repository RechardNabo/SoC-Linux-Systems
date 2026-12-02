CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic -O2
SRC = ../../src/rpi5_driver_request.c
.PHONY: all test clean
all: test
test: build/test_contract.exe
	./build/test_contract.exe
build/test_contract.exe: test_contract.c $(SRC) ../../src/rpi5_driver_request.h
	@mkdir -p build
	$(CC) $(CFLAGS) -I../../src test_contract.c $(SRC) -o $@
clean:
	rm -rf build
