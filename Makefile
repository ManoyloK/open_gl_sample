########################################################################
####################### Makefile Template ##############################
########################################################################

# Compiler settings - Can be customized.
# default compiler
CC = g++
# include debug symbols
CXXFLAGS = -std=c++11 -g -Wall -Isources/glfw/include -Isources/glad/include
CFLAGS = -g
LDFLAGS = -Lsources/glfw/lib-universal -lglfw3 -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo

# Optional sanitizer (AddressSanitizer).
# Use SANITIZE=address when invoking make.
ifeq ($(SANITIZE),address)
	CC = clang++
	CXXFLAGS += -fsanitize=address -fno-omit-frame-pointer
	CFLAGS += -fsanitize=address -fno-omit-frame-pointer
	LDFLAGS += -fsanitize=address
endif

# Makefile settings - Can be customized.
APPNAME = myapp
EXT = .cpp
SRCDIR = src
OBJDIR = obj

# GLAD source files
GLAD_SRC = sources/glad/src/gl.c
GLAD_OBJ = $(OBJDIR)/gl.o
############## Do not change anything from here downwards! #############
SRC = $(wildcard $(SRCDIR)/*$(EXT))
OBJ = $(SRC:$(SRCDIR)/%$(EXT)=$(OBJDIR)/%.o) $(GLAD_OBJ)
DEP = $(OBJ:$(OBJDIR)/%.o=%.d)
# UNIX-based OS variables & settings
RM = rm
DELOBJ = $(OBJ)
# Windows OS variables & settings
DEL = del
EXE = .exe
WDELOBJ = $(SRC:$(SRCDIR)/%$(EXT)=$(OBJDIR)\\%.o)


########################################################################
####################### Targets beginning here #########################
########################################################################

all: $(APPNAME)

# Builds the app
$(APPNAME): $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

# Creates the dependecy rules
%.d: $(SRCDIR)/%$(EXT)
	@$(CPP) $(CFLAGS) $< -MM -MT $(@:%.d=$(OBJDIR)/%.o) >$@

# Includes all .h files
-include $(DEP)

# Building rule for .o files and its .c/.cpp in combination with all .h
$(OBJDIR)/%.o: $(SRCDIR)/%$(EXT)
	$(CC) $(CXXFLAGS) -o $@ -c $<

# Building rule for GLAD C file
$(OBJDIR)/gl.o: $(GLAD_SRC)
	gcc $(CFLAGS) -Isources/glad/include -o $@ -c $<

################### Cleaning rules for Unix-based OS ###################
# Cleans complete project
.PHONY: clean
clean:
	@echo "Cleaning..."
	@rm -f $(DELOBJ) $(DEP) $(APPNAME)

# Cleans only all files with the extension .d
.PHONY: cleandep
cleandep:
	@echo "Cleaning dependency files..."
	@rm -f $(DEP)

#################### Cleaning rules for Windows OS #####################
# Cleans complete project
.PHONY: cleanw
cleanw:
	$(DEL) $(WDELOBJ) $(DEP) $(APPNAME)$(EXE)

# Cleans only all files with the extension .d
.PHONY: cleandepw
cleandepw:
	$(DEL) $(DEP)

run: $(APPNAME)
	./$(APPNAME)