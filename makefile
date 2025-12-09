hepsi: derle calistir

# Derleme ayarlari
CC = g++
CFLAGS = -std=c++11 -Wall -Wextra -I./include/

SRCDIR = ./src
LIBDIR = ./lib
BINDIR = ./bin

OBJ_MAIN      = $(LIBDIR)/main.o
OBJ_SHAPE     = $(LIBDIR)/Shape.o
OBJ_TRIANGLE  = $(LIBDIR)/Triangle.o
OBJ_RECTANGLE = $(LIBDIR)/Rectangle.o
OBJ_STAR      = $(LIBDIR)/Star.o
OBJ_LISTS     = $(LIBDIR)/Lists.o
OBJ_SCENE     = $(LIBDIR)/Scene.o

OBJS = $(OBJ_MAIN) $(OBJ_SHAPE) $(OBJ_TRIANGLE) $(OBJ_RECTANGLE) $(OBJ_STAR) $(OBJ_LISTS) $(OBJ_SCENE)

derle:
	if not exist $(LIBDIR) mkdir $(LIBDIR)
	if not exist $(BINDIR) mkdir $(BINDIR)
	$(CC) $(CFLAGS) -c $(SRCDIR)/main.cpp      -o $(OBJ_MAIN)
	$(CC) $(CFLAGS) -c $(SRCDIR)/Shape.cpp     -o $(OBJ_SHAPE)
	$(CC) $(CFLAGS) -c $(SRCDIR)/Triangle.cpp  -o $(OBJ_TRIANGLE)
	$(CC) $(CFLAGS) -c $(SRCDIR)/Rectangle.cpp -o $(OBJ_RECTANGLE)
	$(CC) $(CFLAGS) -c $(SRCDIR)/Star.cpp      -o $(OBJ_STAR)
	$(CC) $(CFLAGS) -c $(SRCDIR)/Lists.cpp     -o $(OBJ_LISTS)
	$(CC) $(CFLAGS) -c $(SRCDIR)/Scene.cpp     -o $(OBJ_SCENE)
	$(CC) $(CFLAGS) $(OBJS) -o $(BINDIR)/Program.exe

calistir:
	.\bin\Program.exe

temizle:
	del /Q $(LIBDIR)\*.o
	del /Q $(BINDIR)\Program.exe
