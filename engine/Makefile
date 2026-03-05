CXX = g++
AR = ar
LD = g++
WINDRES = windres

# Global configuration
INC = -I../dependencies/glm/include -Iinclude
CFLAGS = -Wall -std=c++17 -fPIC -fexceptions
RCFLAGS =
RESINC =
LIBDIR =
LIB = -lGL -lGLU -lglut -lfreeimage
LDFLAGS = -Wl,-rpath,./bin/Debug

# Debug configuration
INC_DEBUG = $(INC)
CFLAGS_DEBUG = $(CFLAGS) -g -D_DEBUG
RESINC_DEBUG = $(RESINC)
RCFLAGS_DEBUG = $(RCFLAGS)
LIBDIR_DEBUG = $(LIBDIR)
LIB_DEBUG = $(LIB)
LDFLAGS_DEBUG = $(LDFLAGS)
OBJDIR_DEBUG = obj/Debug
OUT_DEBUG = bin/Debug/libengine.so

# Release configuration
INC_RELEASE = $(INC)
CFLAGS_RELEASE = $(CFLAGS) -O2
RESINC_RELEASE = $(RESINC)
RCFLAGS_RELEASE = $(RCFLAGS)
LIBDIR_RELEASE = $(LIBDIR)
LIB_RELEASE = $(LIB)
LDFLAGS_RELEASE = $(LDFLAGS) -s
OBJDIR_RELEASE = obj/Release
OUT_RELEASE = bin/Release/libengine.so

# Test configuration
TESTDIR = test
TESTSRCS = $(wildcard $(TESTDIR)/*.cpp)
TESTOBJDIR = obj/Test
TESTOUT = bin/Test/engine_tests_runner
TESTOBJ = $(TESTSRCS:$(TESTDIR)/%.cpp=$(TESTOBJDIR)/%.o)

SOURCES = src/node.cpp \
          src/camera.cpp \
          src/camera_orthographic.cpp \
          src/camera_perspective.cpp \
          src/light.cpp \
          src/light_directional.cpp \
          src/light_omnidirectional.cpp \
          src/light_spot.cpp \
          src/material.cpp \
          src/texture.cpp \
          src/mesh.cpp \
          src/vertex.cpp \
          src/list.cpp \
          src/engine.cpp \
          src/ovo_reader.cpp \
          src/shadow.cpp \
          src/object.cpp

# Object files
OBJ_DEBUG = $(SOURCES:src/%.cpp=$(OBJDIR_DEBUG)/%.o)
OBJ_RELEASE = $(SOURCES:src/%.cpp=$(OBJDIR_RELEASE)/%.o)
all: debug release test

clean: clean_debug clean_release clean_test

# Debug build
before_debug:
	mkdir -p bin/Debug
	mkdir -p $(OBJDIR_DEBUG)

debug: before_debug $(OBJ_DEBUG)
	$(LD) -shared $(LIBDIR_DEBUG) $(OBJ_DEBUG) -o $(OUT_DEBUG) $(LDFLAGS_DEBUG) $(LIB_DEBUG)

$(OBJDIR_DEBUG)/%.o: src/%.cpp
	$(CXX) $(CFLAGS_DEBUG) $(INC_DEBUG) -c $< -o $@

clean_debug:
	rm -f $(OBJ_DEBUG) $(OUT_DEBUG)
	rm -rf bin/Debug $(OBJDIR_DEBUG)

# Release build
before_release:
	mkdir -p bin/Release
	mkdir -p $(OBJDIR_RELEASE)

release: before_release $(OBJ_RELEASE)
	$(LD) -shared $(LIBDIR_RELEASE) $(OBJ_RELEASE) -o $(OUT_RELEASE) $(LDFLAGS_RELEASE) $(LIB_RELEASE)

$(OBJDIR_RELEASE)/%.o: src/%.cpp
	$(CXX) $(CFLAGS_RELEASE) $(INC_RELEASE) -c $< -o $@

clean_release:
	rm -f $(OBJ_RELEASE) $(OUT_RELEASE)
	rm -rf bin/Release $(OBJDIR_RELEASE)

# Test build
before_test:
	mkdir -p bin/Test
	mkdir -p $(TESTOBJDIR)

test: debug before_test $(TESTOBJ)
	$(LD) $(TESTOBJ) -o $(TESTOUT) $(LIBDIR) -L./bin/Debug -lengine $(LIB) $(LDFLAGS)

$(TESTOBJDIR)/%.o: $(TESTDIR)/%.cpp
	$(CXX) $(CFLAGS_DEBUG) $(INC) -c $< -o $@

clean_test:
	rm -f $(TESTOBJ) $(TESTOUT)
	rm -rf bin/Test $(TESTOBJDIR)

run_test: test
	LD_LIBRARY_PATH=bin/Debug ./$(TESTOUT)

.PHONY: all clean before_debug debug clean_debug before_release release clean_release before_test test clean_test run_test
