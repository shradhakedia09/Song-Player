CC = gcc
CFLAGS = -Wall -Wextra -std=c11

OBJS = main.o utils.o songs.o albums.o playlist.o

# Default target
all: c_unplugged

# Link object files into executable
c_unplugged: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# Compile each .c file into .o, with specific headers
main.o: main.c data_structures.h utils.h songs.h albums.h playlist.h
	$(CC) $(CFLAGS) -c $< -o $@

utils.o: utils.c utils.h data_structures.h
	$(CC) $(CFLAGS) -c $< -o $@

songs.o: songs.c songs.h data_structures.h utils.h
	$(CC) $(CFLAGS) -c $< -o $@

albums.o: albums.c albums.h data_structures.h utils.h songs.h
	$(CC) $(CFLAGS) -c $< -o $@

playlist.o: playlist.c playlist.h data_structures.h utils.h songs.h albums.h
	$(CC) $(CFLAGS) -c $< -o $@

# Clean compiled files
clean:
	rm -f $(OBJS) c_unplugged
