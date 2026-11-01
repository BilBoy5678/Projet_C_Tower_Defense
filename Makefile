CC = gcc
CFLAGS = -Wall -Wextra

ifeq ($(OS),Windows_NT)
    LIBS = -lmingw32 -lSDLmain -lSDL -lSDL_gfx -lm
else
    LIBS = -lSDL -lSDL_gfx -lm
endif

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

tower_defense: $(OBJ)
	$(CC) $(OBJ) -o tower_defense $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o tower_defense tower_defense.exe