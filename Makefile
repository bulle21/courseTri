# course de tris : make, puis ./courseTri
# raylib est cherchee dans /usr/local ; sinon : make RAYLIB=/autre/dossier

RAYLIB = /usr/local
CC = cc
CFLAGS = -std=gnu99 -O2 -I$(RAYLIB)/include

ifeq ($(shell uname),Darwin)
LIBS = -framework Cocoa -framework IOKit -framework OpenGL -framework QuartzCore -framework CoreFoundation
else
LIBS = -lGL -lm -lpthread -ldl -lrt -lX11
endif

courseTri: courseTri.c
	$(CC) $(CFLAGS) courseTri.c -o courseTri -L$(RAYLIB)/lib -lraylib $(LIBS)

clean:
	rm -f courseTri
