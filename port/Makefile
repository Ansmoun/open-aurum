CC      ?= cc
CFLAGS  ?= -O2 -std=c99 -Wall -Wextra -Isrc
LDFLAGS ?= -lm

SRC := src/datfile.c src/raster.c src/atlas.c src/map.c src/dialog.c src/camera.c src/bossanim.c src/boss.c src/objdraw.c src/unitstat.c src/item.c src/mystat.c src/resetstat.c src/unitpool.c src/paperdoll.c src/main.c
BIN := build/paperdoll

all: $(BIN)

$(BIN): $(SRC) src/paperdoll.h src/map.h src/datfile.h src/atlas.h src/raster.h src/dialog.h src/camera.h src/bossanim.h src/bossanim_tables.h src/boss.h src/objdraw.h src/tables.h
	@mkdir -p build
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o $@

clean:
	rm -rf build

.PHONY: all clean
