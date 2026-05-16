#  Makefile 
#  Auteur : Farès BELHADJ
#  Email  : amsi@up8.edu
#  Date   : 29/04/2026
# définition des commandes utilisées
SHELL=zsh
CC = gcc
ECHO = echo
RM = rm -f
TAR = tar
ZIP = zip
MKDIR = mkdir
CHMOD = chmod
CP = rsync -R
UPX = upx
# déclaration des options du compilateur
CFLAGS = -Wall -Os -ffunction-sections -fdata-sections
CPPFLAGS = -I. -Wno-deprecated-non-prototype
LDFLAGS = -lm -Wl,-dead_strip -Wl,-x
# définition des fichiers et dossiers

## concerne la compression
BINDIR = bin
SHADERS = $(wildcard shaders/*.?s)
AUDIOFILE = assets/bwv849a.mid
ZIPFILES = bin/shaders.zip bin/music.zip

## le reste
PACKNAME = demo
PROGNAME = 64k
VERSION = 1.1
distdir = $(PACKNAME)_$(PROGNAME)-$(VERSION)
HEADERS = animations.h audioHelper.h noise.h unzip/crypt.h unzip/gfstdlib.h unzip/ioapi.h unzip/iowin32.h unzip/unzip.h
METAC = unzip/miniunz.mc
GENC = $(METAC:.mc=.c)
SRC = animations.c audioHelper.c noise.c window.c ouverture.c scene1.c scene2.c scene3.c scene4.c credits.c unzip/ioapi.c unzip/unzip.c unzip/gfstdlib.c
SOURCES = $(METAC) $(SRC)
OBJ = $(SRC:.c=.o) $(GENC:.c=.o)
EXTRAFILES = README.md COPYING $(wildcard shaders/*.?s assets/*)
DISTFILES = $(SOURCES) Makefile $(HEADERS) $(EXTRAFILES)

# Traitements automatiques pour ajout de chemins et options (ne pas modifier)
ifneq (,$(shell ls -d /usr/local/include 2>/dev/null | tail -n 1))
	CPPFLAGS += -I/usr/local/include
endif
ifneq (,$(shell ls -d /opt/local/include 2>/dev/null | tail -n 1))
	CPPFLAGS += -I/opt/local/include
endif
ifneq (,$(shell ls -d $(HOME)/local/include 2>/dev/null | tail -n 1))
	CPPFLAGS += -I$(HOME)/local/include
endif
ifneq (,$(shell ls -d /usr/local/lib 2>/dev/null | tail -n 1))
	LDFLAGS += -L/usr/local/lib
endif
ifneq (,$(shell ls -d /opt/local/lib 2>/dev/null | tail -n 1))
	LDFLAGS += -L/opt/local/lib
endif
ifneq (,$(shell ls -d $(HOME)/local/lib 2>/dev/null | tail -n 1))
	LDFLAGS += -L$(HOME)/local/lib
endif
ifeq ($(shell uname),Darwin)
	MACOSX_DEPLOYMENT_TARGET=$(shell sw_vers -productVersion | cut -d '.' -f 1-2)
        CFLAGS += -mmacosx-version-min=$(MACOSX_DEPLOYMENT_TARGET)
        LDFLAGS += -framework OpenGL -mmacosx-version-min=$(MACOSX_DEPLOYMENT_TARGET)
else
        LDFLAGS += -lGL
endif
ifeq (, $(shell which $(UPX)))
	UPX = echo "PAS DE upx PRÉSENT SUR CETTE MACHINE : "
endif

CPPFLAGS += $(shell sdl2-config --cflags)
LDFLAGS  += -lGL4Dummies $(shell sdl2-config --libs) -lSDL2_mixer -lSDL2_ttf -lz
all: $(ZIPFILES)
$(ZIPFILES): $(BINDIR) $(AUDIOFILE) $(SHADERS) $(PROGNAME)
	zip bin/music.zip $(AUDIOFILE)
	zip bin/shaders.zip $(SHADERS)
	$(CP) $(PROGNAME) $(BINDIR)
$(PROGNAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(PROGNAME)
	@$(UPX) $(PROGNAME) || echo "upx A RETOURNÉ UNE ERREUR"
$(BINDIR):
	mkdir bin
	mkdir bin/assets
	mkdir bin/shaders
unzip/miniunz.c: unzip/miniunz.mc
	@STR="" && \
	for i in $(SHADERS); do STR+="MMM(\"$$i\");"; done && \
	cat $< | sed -e "s@HERE_MUSIC@"$(AUDIOFILE)"@" | sed -e "s@HERE_SHADERS@"$$STR"@" > $@
%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@
dist: distdir
	$(CHMOD) -R a+r $(distdir)
	$(TAR) zcvf $(distdir).tgz $(distdir)
	$(RM) -r $(distdir)
zip: distdir
	$(CHMOD) -R a+r $(distdir)
	$(ZIP) -r $(distdir).zip $(distdir)
	$(RM) -r $(distdir)
distdir: $(DISTFILES)
	$(RM) -r $(distdir)
	$(MKDIR) $(distdir)
	$(CHMOD) 777 $(distdir)
	$(CP) $(DISTFILES) $(distdir)
clean:
	@$(RM) -r $(PROGNAME) $(OBJ) $(GENC) $(distdir).tgz $(distdir).zip bin gmon.out
	@$(RM) -r *~(N) shaders/*~(N) unzip/*~(N)
