CC = gcc
CFLAGS = -Wall -Wextra -Isrc
CFLAGS += $(shell sdl-config --cflags)

ifeq ($(OS),Windows_NT)
    LIBS = -lmingw32 -lSDLmain -lSDL -lSDL_gfx -lm
else
    LIBS = -lSDL -lSDL_gfx -lm
endif

SRC = $(wildcard src/*.c) $(wildcard src/*/*.c)
OBJ = $(SRC:.c=.o)

tower_defense: $(OBJ)
	$(CC) $(OBJ) -o tower_defense $(LIBS)

# On indique ici que les .o dépendent aussi des .h dans src/
src/map.o: src/map.c src/map.h
	$(CC) $(CFLAGS) -c src/map.c -o src/map.o

src/main.o: src/main.c src/map.h
	$(CC) $(CFLAGS) -c src/main.c -o src/main.o

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o tower_defense tower_defense.exe

test_tir: tests/test_tir.c
	$(CC) $(CFLAGS) tests/test_tir.c -o test_tir $(LIBS)

test_tower: tests/test_tower.c src/tower/tower.c src/tower/projectile.c
	$(CC) -Wall -Wextra -Isrc tests/test_tower.c src/tower/tower.c src/tower/projectile.c -o test_tower -lm

test_behavior: tests/test_behavior.c src/tower/tower.c src/tower/behavior.c src/tower/projectile.c
	$(CC) -Wall -Wextra -Isrc tests/test_behavior.c src/tower/tower.c src/tower/behavior.c src/tower/projectile.c -o test_behavior -lm