OBJS = source/mine.cpp

#Change compiler here if required
CC = g++

OBJ_NAME = mine

#Windows (MinGW-w64): build mine.exe and link the runtime statically,
#so it also runs outside of the MinGW/MSYS2 shell
ifeq ($(OS),Windows_NT)
OBJ_NAME = mine.exe
LINKER_FLAGS = -static
endif

all :
	$(CC) $(OBJS) -std=c++11 $(LINKER_FLAGS) -o $(OBJ_NAME)
