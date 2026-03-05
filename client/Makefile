CXX = g++
AR = ar
LD = g++
WINDRES = windres

# Include directories
INC = -I../engine/include -I../dependencies/glm/include -Iinclude

# Compiler flags
CFLAGS = -Wall -std=c++20 -fexceptions
RCFLAGS =
RESINC =

# Library directories
LIBDIR = -L../engine/bin/Release -L../engine/bin/Debug
LIB = -lengine
LDFLAGS =

# Resource directories
RESOURCE_DIR = textures
SCENE_FILE = scene.ovo

# Debug build settings
INC_DEBUG = $(INC)
CFLAGS_DEBUG = $(CFLAGS) -g -D_DEBUG
RESINC_DEBUG = $(RESINC)
RCFLAGS_DEBUG = $(RCFLAGS)
LIBDIR_DEBUG = $(LIBDIR) -L../engine/bin/Debug
LIB_DEBUG = $(LIB)
LDFLAGS_DEBUG = $(LDFLAGS) -Wl,-rpath,'$$ORIGIN:$$ORIGIN/../engine/bin/Debug'
OBJDIR_DEBUG = obj/Debug
DEP_DEBUG =
OUT_DEBUG = bin/Debug/client

# Release build settings
INC_RELEASE = $(INC)
CFLAGS_RELEASE = $(CFLAGS) -O2
RESINC_RELEASE = $(RESINC)
RCFLAGS_RELEASE = $(RCFLAGS)
LIBDIR_RELEASE = $(LIBDIR) -L../engine/bin/Release
LIB_RELEASE = $(LIB)
LDFLAGS_RELEASE = $(LDFLAGS) -s -Wl,-rpath,'$$ORIGIN:$$ORIGIN/../engine/bin/Release'
OBJDIR_RELEASE = obj/Release
DEP_RELEASE =
OUT_RELEASE = bin/Release/client

# Source files
SRCS = src/main.cpp src/free_camera.cpp src/chessgame.cpp

# Object files
OBJ_DEBUG = $(SRCS:src/%.cpp=$(OBJDIR_DEBUG)/%.o)
OBJ_RELEASE = $(SRCS:src/%.cpp=$(OBJDIR_RELEASE)/%.o)

# Targets and rules
all: debug release

clean: clean_debug clean_release

before_debug:
	test -d bin/Debug || mkdir -p bin/Debug
	test -d $(OBJDIR_DEBUG) || mkdir -p $(OBJDIR_DEBUG)
	cp ../engine/bin/Debug/libengine.so bin/Debug/
	
after_debug:

debug: before_debug out_debug after_debug

out_debug: before_debug $(OBJ_DEBUG) $(DEP_DEBUG)
	$(LD) $(OBJ_DEBUG) $(LIBDIR_DEBUG) -o $(OUT_DEBUG) $(LIB_DEBUG) $(LDFLAGS_DEBUG)

$(OBJDIR_DEBUG)/%.o: src/%.cpp
	$(CXX) $(CFLAGS_DEBUG) $(INC_DEBUG) -c $< -o $@

clean_debug:
	rm -f $(OBJ_DEBUG) $(OUT_DEBUG)
	rm -rf bin/Debug
	rm -rf $(OBJDIR_DEBUG)

before_release:
	test -d bin/Release || mkdir -p bin/Release
	test -d $(OBJDIR_RELEASE) || mkdir -p $(OBJDIR_RELEASE)
	cp -r $(RESOURCE_DIR) bin/Release/ || true
	cp $(SCENE_FILE) bin/Release/ || true
	cp ../engine/bin/Release/libengine.so bin/Release/

after_release:

release: before_release out_release after_release

out_release: before_release $(OBJ_RELEASE) $(DEP_RELEASE)
	$(LD) $(LIBDIR_RELEASE) -o $(OUT_RELEASE) $(OBJ_RELEASE) $(LDFLAGS_RELEASE) $(LIB_RELEASE)

$(OBJDIR_RELEASE)/%.o: src/%.cpp
	$(CXX) $(CFLAGS_RELEASE) $(INC_RELEASE) -c $< -o $@

clean_release:
	rm -f $(OBJ_RELEASE) $(OUT_RELEASE)
	rm -rf bin/Release
	rm -rf $(OBJDIR_RELEASE)

run: run_release

run_release: release
	LD_LIBRARY_PATH=../engine/bin/Release:$$LD_LIBRARY_PATH ./$(OUT_RELEASE)

run_debug: debug
	LD_LIBRARY_PATH=../engine/bin/Debug:$$LD_LIBRARY_PATH ./$(OUT_DEBUG)

.PHONY: before_debug after_debug clean_debug before_release after_release clean_release
