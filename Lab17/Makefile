CC ?= cc
CFLAGS ?= -Wall -Wextra -Werror -O0 -std=c11
THREAD_FLAGS ?= -pthread

.PHONY: all test clean

all: fire_two fire

fire_two: fire_two.c experiment.c experiment.h
	$(CC) $(CFLAGS) $(THREAD_FLAGS) -o $@ fire_two.c experiment.c

fire: fire.c experiment.c experiment.h
	$(CC) $(CFLAGS) $(THREAD_FLAGS) -o $@ fire.c experiment.c

test: all
	./fire_two
	./fire

clean:
	rm -f fire fire_two
