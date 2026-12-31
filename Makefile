# course de tris
#   make            compile les trois programmes
#   make ncurses    compile seulement la version terminal (sans raylib)
#   make clean      efface les programmes (ou make propre, ou make mrproper)
# raylib est cherchee dans /usr/local ; sinon : make RAYLIB=/autre/dossier

RAYLIB = /usr/local
CC = cc
CFLAGS = -O2
RAYFLAGS = -I$(RAYLIB)/include -L$(RAYLIB)/lib -lraylib

ifeq ($(shell uname),Darwin)
LIBS = -framework Cocoa -framework IOKit -framework OpenGL -framework QuartzCore -framework CoreFoundation
else
LIBS = -lGL -lm -lpthread -ldl -lrt -lX11
endif

all: courseTri course-tris courseTri-ncurses

ncurses: courseTri-ncurses

courseTri: courseTri.c
	$(CC) -std=gnu99 $(CFLAGS) courseTri.c -o courseTri $(RAYFLAGS) $(LIBS)

course-tris: course-tris.c
	$(CC) -std=c99 $(CFLAGS) course-tris.c -o course-tris $(RAYFLAGS) $(LIBS)

courseTri-ncurses: courseTri-ncurses.c
	$(CC) -std=gnu99 $(CFLAGS) courseTri-ncurses.c -o courseTri-ncurses -lncurses

clean:
	rm -f courseTri course-tris courseTri-ncurses

propre mrproper: clean

.PHONY: all ncurses clean propre mrproper
