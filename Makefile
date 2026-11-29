CC      = clang
CFLAGS  = -std=gnu11 -Wall -Wextra -pedantic -g
LDFLAGS =

# Homebrew installe ncurses en « keg-only » : on ajoute son pkg-config au chemin
BREW_NCURSES := $(shell brew --prefix ncurses 2>/dev/null)
PKG_CONFIG := PKG_CONFIG_PATH="$(if $(BREW_NCURSES),$(BREW_NCURSES)/lib/pkgconfig:)$$PKG_CONFIG_PATH" pkg-config
PKGS := ncursesw sdl2 SDL2_image SDL2_ttf
CFLAGS += $(shell $(PKG_CONFIG) --cflags $(PKGS))
LDFLAGS += $(shell $(PKG_CONFIG) --libs $(PKGS))

# make DEBUG=1 ... : build avec AddressSanitizer (objets séparés dans obj-debug/)
ifeq ($(DEBUG),1)
CFLAGS  += -O0 -fsanitize=address -fno-omit-frame-pointer
LDFLAGS += -fsanitize=address
OBJDIR  = obj-debug
else
CFLAGS  += -O2
OBJDIR  = obj
endif

# --- CONFIGURATION DES DOSSIERS ---
SRCDIR = src
BINDIR = bin
INCDIR = include
TESTSDIR = tests

# Trouve TOUS les .c dans src et ses sous-dossiers
SRC = $(shell find $(SRCDIR) -name "*.c")
# Trouve TOUS les dossiers dans include pour les ajouter au -I
INC_DIRS = $(shell find $(INCDIR) -type d)
CFLAGS += $(addprefix -I,$(INC_DIRS))

# Transforme src/chemin/fichier.c en obj/chemin/fichier.o
OBJ = $(SRC:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
EXE = $(BINDIR)/carcassonne

OBJ_NO_MAIN = $(filter-out $(OBJDIR)/main.o, $(OBJ))
SRC_TESTS = $(shell find $(TESTSDIR) -name "test_*.c" 2>/dev/null)
EXE_TESTS = $(patsubst $(TESTSDIR)/test_%.c, $(BINDIR)/test_%, $(SRC_TESTS))

# --- RÈGLES ---

all: $(EXE)

req:
	@if command -v brew >/dev/null 2>&1; then \
		echo "==> Installation des dépendances via Homebrew..."; \
		brew install sdl2 sdl2_image sdl2_ttf ncurses pkg-config; \
	elif command -v apt-get >/dev/null 2>&1; then \
		echo "==> Installation des dépendances via apt (SDL2, SDL2_image, SDL2_ttf, ncurses)..."; \
		sudo apt-get install -y libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libncursesw5-dev pkg-config clang; \
		echo "==> Dépendances installées."; \
	else \
		echo "==> Gestionnaire de paquets 'apt' introuvable."; \
		echo "==> Veuillez installer manuellement les dépendances suivantes :"; \
		echo "    - SDL2 (ex: libsdl2-dev)"; \
		echo "    - SDL2_image (ex: libsdl2-image-dev)"; \
		echo "    - SDL2_ttf (ex: libsdl2-ttf-dev)"; \
		echo "    - ncurses (ex: libncursesw5-dev)"; \
		echo "    - pkg-config"; \
		echo "    - clang"; \
	fi

cli: $(EXE)
	@echo "==> Lancement de la version CLI..."
	./$(EXE) --mode cli

sdl: $(EXE)
	@echo "==> Lancement de la version SDL..."
	./$(EXE) --mode sdl

test: $(OBJ_NO_MAIN) $(EXE_TESTS)
	@echo "==> Exécution des tests unitaires..."
	@if [ -z "$(EXE_TESTS)" ]; then \
		echo "Aucun fichier de test trouvé dans le dossier '$(TESTSDIR)'."; \
		exit 1; \
	fi
	@for t in $(EXE_TESTS); do \
		echo "Exécution de $$t..."; \
		if command -v setarch >/dev/null 2>&1; then \
			setarch $$(uname -m) -R ./$$t || exit 1; \
		else \
			./$$t || exit 1; \
		fi; \
	done
	@echo "==> Tous les tests sont passés avec succès !"

clean:
	rm -rf obj obj-debug $(BINDIR)

# --- LINKAGE ---
$(EXE): $(OBJ)
	@mkdir -p $(BINDIR)
	$(CC) $(OBJ) -o $(EXE) $(LDFLAGS)

# --- COMPILATION des .o ---
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# --- COMPILATION DES TESTS ---
$(BINDIR)/test_%: $(TESTSDIR)/test_%.c $(OBJ_NO_MAIN)
	@mkdir -p $(BINDIR)
	$(CC) $(CFLAGS) $< $(OBJ_NO_MAIN) -o $@ $(LDFLAGS)

.PHONY: all req cli sdl test clean
