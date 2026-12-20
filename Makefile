# Compiler and options
CC     = gcc
CFLAGS = -Wall -Wextra -g -Iinclude
LDLIBS = -lm

HEADERS = include/particles.h include/pusher.h include/grid.h include/deposit.h include/poisson.h
TESTS   = build/test_pusher_uniform build/test_pusher_harmonic build/test_grid build/test_deposit build/test_poisson build/test_poisson_convergence

# Default target: build all tests
all: $(TESTS)

# Pusher module
build/pusher.o: src/pusher.c $(HEADERS)
	mkdir -p build
	$(CC) $(CFLAGS) -c src/pusher.c -o build/pusher.o

# Grid module
build/grid.o: src/grid.c $(HEADERS)
	mkdir -p build
	$(CC) $(CFLAGS) -c src/grid.c -o build/grid.o

# Deposit module
build/deposit.o: src/deposit.c $(HEADERS)
	mkdir -p build
	$(CC) $(CFLAGS) -c src/deposit.c -o build/deposit.o

# Poisson module
build/poisson.o: src/poisson.c $(HEADERS)
	mkdir -p build
	$(CC) $(CFLAGS) -c src/poisson.c -o build/poisson.o
	

# Test executables
build/test_pusher_uniform: tests/test_pusher_uniform.c build/pusher.o $(HEADERS)
	$(CC) $(CFLAGS) tests/test_pusher_uniform.c build/pusher.o -o build/test_pusher_uniform $(LDLIBS)

build/test_pusher_harmonic: tests/test_pusher_harmonic.c build/pusher.o $(HEADERS)
	$(CC) $(CFLAGS) tests/test_pusher_harmonic.c build/pusher.o -o build/test_pusher_harmonic $(LDLIBS)

build/test_grid: tests/test_grid.c build/grid.o $(HEADERS)
	$(CC) $(CFLAGS) tests/test_grid.c build/grid.o -o build/test_grid $(LDLIBS)

build/test_deposit: tests/test_deposit.c build/deposit.o build/grid.o $(HEADERS)
	$(CC) $(CFLAGS) tests/test_deposit.c build/deposit.o build/grid.o -o build/test_deposit $(LDLIBS)

build/test_poisson: tests/test_poisson.c build/poisson.o build/grid.o $(HEADERS)
	$(CC) $(CFLAGS) tests/test_poisson.c build/poisson.o build/grid.o -o build/test_poisson $(LDLIBS)

build/test_poisson_convergence: tests/test_poisson_convergence.c build/poisson.o build/grid.o $(HEADERS)
	$(CC) $(CFLAGS) tests/test_poisson_convergence.c build/poisson.o build/grid.o -o build/test_poisson_convergence $(LDLIBS)


# Run all tests and save their output
test: $(TESTS)
	mkdir -p output
	./build/test_pusher_uniform > output/uniform.txt
	./build/test_pusher_harmonic > output/harmonic.txt
	./build/test_grid
	./build/test_deposit
	./build/test_poisson
	./build/test_poisson_convergence > output/poisson_convergence.txt

# Build the figures from the outputs
figures: test
	python3 scripts/plot_uniform.py
	python3 scripts/plot_harmonic.py
	python3 scripts/plot_poisson_convergence.py


# Remove everything that can be regenerated
clean:
	rm -rf build output

.PHONY: all test figures clean