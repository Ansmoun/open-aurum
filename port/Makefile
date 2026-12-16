# .RECIPEPREFIX hace las recetas independientes de los TABs (robusto a copiar/pegar).
.RECIPEPREFIX := >
CC      ?= cc
CFLAGS  ?= -O2 -std=c99 -Wall -Wextra -Isrc
LDFLAGS ?= -lm

SRC := src/datfile.c src/raster.c src/atlas.c src/map.c src/dialog.c src/event.c src/cutscene.c src/move.c src/npc.c src/camera.c src/bossanim.c src/boss.c src/objdraw.c src/unitstat.c src/item.c src/inventory.c src/mystat.c src/resetstat.c src/levelup.c src/unitpool.c src/enemyai.c src/skill.c src/blade.c src/paperdoll.c src/combat.c src/hud.c src/strtable.c src/npcname.c src/minimap.c src/uitext.c src/settings.c src/rng.c src/drop.c src/reward.c src/kill.c src/unitstatus.c src/questemoti.c src/eventtime.c src/popup.c src/alert.c src/questbook.c src/question.c src/popupdraw.c src/strhalf.c src/keyevt.c src/zone.c src/ingamemenu.c src/shop.c src/grp.c src/openimgs.c src/boot.c src/main.c src/effectstate.c src/uibox.c src/screenfx.c src/purchase.c src/questionpopup.c src/sceneinput.c src/touchevent.c src/questbookui.c
BIN := build/paperdoll

all: $(BIN)

$(BIN): $(SRC) src/paperdoll.h src/map.h src/datfile.h src/atlas.h src/raster.h src/dialog.h src/event.h src/cutscene.h src/move.h src/npc.h src/combat.h src/camera.h src/bossanim.h src/bossanim_tables.h src/boss.h src/objdraw.h src/hud.h src/tables.h src/grp.h src/openimgs.h src/boot.h
>mkdir -p build
>$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o $@

clean:
>rm -rf build

# Front-end raylib (requiere RAYLIB_HOME apuntando a una compilacion de
# raylib con libraylib.a en $(RAYLIB_HOME)/src; en el sandbox: ../raylib-src).
RAYLIB_HOME ?= ../raylib-src
RAYLIB_LDFLAGS ?= -lX11 -lXrandr -lXi -lXcursor -lXinerama -lGL
RAYAPP_SRC := $(filter-out src/main.c src/audio.c,$(SRC)) src/audio.c src/grp.c src/openimgs.c src/boot.c src/mainmenu.c src/optionsmenu.c src/selecthero.c src/rayapp.c

build/rayapp: $(RAYAPP_SRC) $(RAYLIB_HOME)/src/libraylib.a
>mkdir -p build
>$(CC) $(CFLAGS) -I$(RAYLIB_HOME)/src $(RAYAPP_SRC) $(LDFLAGS) -L$(RAYLIB_HOME)/src -lraylib $(RAYLIB_LDFLAGS) -Wl,--allow-multiple-definition -o $@
>@echo "nota: raylib y el port incrustan ambos stb_image; --allow-multiple-definition usa la primera definicion (mismo codigo)"

rayapp: build/rayapp

.PHONY: all clean rayapp
