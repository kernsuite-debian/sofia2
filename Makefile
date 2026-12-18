# Makefile for compiling SoFiA
#
# Optional parameters:
#
#   OMP=true      enable multi-threading using OpenMP (recommended)
#   LANG=C++      use C++ compiler (g++) instead of C compiler (gcc)
#   WCS=AST       use AST library instead of WCSLIB for WCS conversions
#   HDF5=true     compile SoFiA with HDF5 support
#
# Other options:
#
#   CC=...        change C compiler (default: gcc)
#   CXX=...       change C++ compiler (default: g++)
#   DESTDIR=...   change installation directory (default: /usr/bin)
#   OPENMP=...    change OpenMP compiler flag (default: -fopenmp)
#
# Usage examples:
#
#   make                                     single-threaded
#   make OMP=true                            multi-threaded
#   make OMP=true WCS=AST                    multi-threaded; using AST instead of WCSLIB
#   make OMP=true HDF5=true                  multi-threaded; support for HDF5 files
#   make LANG=C++                            using C++ instead of C compiler
#   make CC=icc CFLAGS=-O3 OPENMP=-openmp    using Intel C Compiler with OpenMP (not tested)
#   make install                             install sofia in DESTDIR (default: /usr/bin)
#   make clean                               remove object files after compilation


# Source files
SOURCES = src/Array_dbl.c \
          src/Array_siz.c \
          src/Array_chr.c \
          src/Catalog.c \
          src/common.c \
          src/DataCube.c \
          src/Header.c \
          src/Help.c \
          src/LinkerPar.c \
          src/Logger.c \
          src/Map.c \
          src/Matrix.c \
          src/Parameter.c \
          src/Path.c \
          src/Source.c \
          src/Stack.c \
          src/statistics_dbl.c \
          src/statistics_flt.c \
          src/String.c \
          src/Table.c

ifeq ($(WCS), AST)
SOURCES += src/WCS_AST.c
else
SOURCES += src/WCS.c
endif

# Object files
OBJECTS = $(SOURCES:.c=.o)

# Target name
TARGET = sofia

# Compilers
CC = gcc
CXX = g++

# Preprocessor flags
CPPFLAGS =

# Compiler flags
CFLAGS = --std=c99 --pedantic -Wall -Wextra -Wshadow -Wno-unknown-pragmas -Wno-unused-function -Wfatal-errors -O3
CXXFLAGS = --std=c++11 --pedantic -Wall -Wextra -Wshadow -Wno-unknown-pragmas -Wno-unused-function -Wfatal-errors -O3

# Linker flags
LDFLAGS = -lm

# WCS library
ifeq ($(WCS), AST)
LDFLAGS += `ast_link`
CPPFLAGS += -DUSING_AST_LIBRARY
else
LDFLAGS += -lwcs
endif

# OpenMP
ifeq ($(OMP), true)
OPENMP = -fopenmp
else
OPENMP =
endif

# HDF5 support
ifeq ($(HDF5), true)
CPPFLAGS += -DINCLUDE_HDF5_SUPPORT
LDFLAGS += -lhdf5
endif

# Installation settings
DESTDIR = /usr/bin
INSTALL_PROGRAM = install -m 755

# Targets
all: $(TARGET)

$(TARGET): $(OBJECTS)
ifeq ($(LANG), C++)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -o $(TARGET) $(OBJECTS) sofia.c $(LDFLAGS) $(OPENMP)
else
	$(CC) $(CPPFLAGS)  $(CFLAGS)   -o $(TARGET) $(OBJECTS) sofia.c $(LDFLAGS) $(OPENMP)
endif

%.o: %.c
ifeq ($(LANG), C++)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@ $(OPENMP)
else
	$(CC)  $(CPPFLAGS) $(CFLAGS)   -c $< -o $@ $(OPENMP)
endif

install: $(TARGET)
	$(INSTALL_PROGRAM) $(TARGET) $(DESTDIR)/$(TARGET)

run: $(TARGET)
	$(TARGET)

clean:
	rm -f src/*.o
