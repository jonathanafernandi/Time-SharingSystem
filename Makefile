CC = gcc
CFLAGS = -Wall -Wextra -std=c99

time_sharing_system: src/time_sharing_system.c
	$(CC) $(CFLAGS) -o time_sharing_system src/time_sharing_system.c

clean:
	rm -f time_sharing_system