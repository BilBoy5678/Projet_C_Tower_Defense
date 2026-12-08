CC = gcc
CFLAGS = -Wall -Wextra -Isrc
CFLAGS += $(shell sdl-config --cflags)
CFLAGS += -MMD -MP

ifeq ($(OS),Windows_NT)
    LIBS = -lmingw32 -lSDLmain -lSDL -lSDL_gfx -lm
else
    LIBS = -lSDL -lSDL_gfx -lm
endif

SRC = $(wildcard src/*.c) $(wildcard src/*/*.c)
OBJ = $(SRC:.c=.o)
TOWER = src/tower/tower.c src/tower/behavior.c src/tower/projectile.c src/tower/orb.c src/map/enemy.c

-include $(OBJ:.o=.d)

tower_defense: $(OBJ)
	$(CC) $(OBJ) -o tower_defense $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test_tower: tests/test_tower.c $(TOWER)
	$(CC) -Wall -Wextra -Isrc tests/test_tower.c $(TOWER) -o test_tower -lm

test_behavior: tests/test_behavior.c $(TOWER)
	$(CC) -Wall -Wextra -Isrc tests/test_behavior.c $(TOWER) -o test_behavior -lm

test_projectile: tests/test_projetile.c src/tower/projectile.c
	$(CC) -Wall -Wextra -Isrc tests/test_projetile.c src/tower/projectile.c -o test_projectile -lm

test_tir: tests/test_tir.c
	$(CC) $(CFLAGS) tests/test_tir.c -o test_tir $(LIBS)

test_sdl: tests/test_sdl.c src/tower/tower_loader.c src/map/enemy_loader.c $(TOWER)
	$(CC) $(CFLAGS) tests/test_sdl.c src/tower/tower_loader.c src/map/enemy_loader.c $(TOWER) -o test_sdl $(LIBS)

test_loader: tests/test_loader.c src/tower/tower_loader.c $(TOWER)
	$(CC) -Wall -Wextra -Isrc tests/test_loader.c src/tower/tower_loader.c $(TOWER) -o test_loader -lm

test_map: tests/test_map.c src/pathfinding.c src/level.c src/map/enemy.c src/map/enemy_loader.c
	$(CC) -Wall -Wextra -Isrc tests/test_map.c src/pathfinding.c src/level.c src/map/enemy.c src/map/enemy_loader.c -o test_map -lm

test_enemy: tests/test_enemy.c src/map/enemy.c
	$(CC) -Wall -Wextra -Isrc tests/test_enemy.c src/map/enemy.c -o test_enemy

test_bonus: tests/test_bonus.c $(TOWER)
	$(CC) -Wall -Wextra -Isrc tests/test_bonus.c $(TOWER) -o test_bonus -lm

clean:
	rm -f src/*.o src/*/*.o src/*.d src/*/*.d tower_defense tower_defense.exe test_* test_*.exe

.PHONY: clean

