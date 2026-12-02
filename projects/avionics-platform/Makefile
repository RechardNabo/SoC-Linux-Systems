CC := gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
PY ?= py -3
BUILD_DIR := build

INCLUDES := -Ifirmware/protocols/arinc429/include \
            -Ifirmware/lib/ring_buffer/include \
            -Ifirmware/pal/include

A429_SRC := firmware/protocols/arinc429/src/a429.c
RB_SRC := firmware/lib/ring_buffer/src/ring_buffer.c

TESTS := $(BUILD_DIR)/test_a429 \
         $(BUILD_DIR)/test_ring_buffer \
         $(BUILD_DIR)/test_pal_headers

.PHONY: all test test-gcc test-ceedling test-python test-targets trace clean

all: test

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/test_a429: tests/host/test_a429.c $(A429_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ tests/host/test_a429.c $(A429_SRC)

$(BUILD_DIR)/test_ring_buffer: tests/host/test_ring_buffer.c $(RB_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ tests/host/test_ring_buffer.c $(RB_SRC)

$(BUILD_DIR)/test_pal_headers: tests/host/test_pal_headers.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ tests/host/test_pal_headers.c

trace:
	$(PY) tools/trace_check.py process/requirements/traceability.csv tests/host

test: test-gcc test-ceedling test-python

test-gcc: $(TESTS) trace
	./$(BUILD_DIR)/test_a429
	./$(BUILD_DIR)/test_ring_buffer
	./$(BUILD_DIR)/test_pal_headers

test-ceedling:
	cd tests/ceedling && ceedling test:all

test-python:
	$(PY) -m pytest -q tests/python

test-targets:
	$(MAKE) -C targets/rpi3b test
	$(MAKE) -C targets/rpi5 test
	$(MAKE) -C targets/bpi-m5 test

clean:
	rm -rf $(BUILD_DIR)
	cd tests/ceedling && ceedling clean
	rm -rf tests/python/__pycache__ tests/python/.pytest_cache
	$(MAKE) -C targets/rpi3b clean
	$(MAKE) -C targets/rpi5 clean
	$(MAKE) -C targets/bpi-m5 clean
