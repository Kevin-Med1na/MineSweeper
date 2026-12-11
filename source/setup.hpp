#pragma once

#include <cstdlib>
#include <iostream>
#include <string>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

//missing from older MinGW headers
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <csignal>
#include <unistd.h>
#include <termios.h>
#endif

enum GAME_MODE
{
	BEGINNER = 1,
	INTERMEDIATE,
	EXPERT,
	CUSTOM
};

GAME_MODE gameMode;

enum GAME_STATE
{
	VICTORY,
	DEFEAT,
	RUNNING
};

GAME_STATE gameState = RUNNING;

bool QUICKCLEAR = false; //controls whether quick clear has been enabled

//only used with startSweep()
enum POSOFCELL
{
	CENTRE,
	EDGE,
	CORNER
};

enum DIR_X
{
	NULL_DIR_X = 0,
	LEFT = -1,
	RIGHT = 1
};

enum DIR_Y
{
	NULL_DIR_Y = 0,
	UP = -1,
	DOWN = 1
};

const std::string endl = "\n";

//ANSI escape sequences to control the terminal
const std::string cursor_home = "\033[H";
const std::string clear_line = "\033[K";  //erase from the cursor to the end of the line
const std::string clear_below = "\033[J"; //erase from the cursor to the end of the screen
const std::string hide_cursor = "\033[?25l";
const std::string show_cursor = "\033[?25h";

using KEY = char;

enum KEYS
{
	K_ESC = '\033',
	K_BRAC_OPEN = '[',
	K_UP = 'A',
	K_DOWN = 'B',
	K_LEFT = 'D',
	K_RIGHT = 'C',
	K_F = 'f',		//flag a cell
	K_S = 's',		//sweep an area
	K_ENTER = '\n', //sweep an area
	K_SPACE = ' '   //flag a cell
};

enum VI_KEYS
{
	K_K = 75,
	K_J = 74,
	K_H = 72,
	K_L = 76,
	K_k = 107,
	K_j = 106,
	K_h = 104,
	K_l = 108
};

#ifdef _WIN32

//console settings saved by setupConsole(), put back on exit
DWORD origOutputMode;
UINT origOutputCP;

void restoreConsole()
{
	std::cout << show_cursor << std::flush;
	SetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), origOutputMode);
	SetConsoleOutputCP(origOutputCP);
}

BOOL WINAPI consoleCtrlHandler(DWORD)
{
	restoreConsole();
	return FALSE; //let the default handler end the program
}

//enables ANSI escape sequences and UTF-8 output in the Windows console
void setupConsole()
{
	HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
	GetConsoleMode(out, &origOutputMode);
	origOutputCP = GetConsoleOutputCP();

	SetConsoleMode(out, origOutputMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	SetConsoleOutputCP(CP_UTF8);

	std::atexit(restoreConsole);
	SetConsoleCtrlHandler(consoleCtrlHandler, TRUE);
}

//reads key presses straight from the console input buffer, so there is no
//line buffering or echo, and the console mode is left untouched.
//Arrow keys return the last byte of their escape sequence and CR is mapped
//to '\n' (like ICRNL), so getKey() sees the same keys as on POSIX
char getch()
{
	INPUT_RECORD rec;
	DWORD count;
	while (true)
	{
		if (!ReadConsoleInputA(GetStdHandle(STD_INPUT_HANDLE), &rec, 1, &count))
		{
			std::cerr << "ReadConsoleInput() failed: run MineSweeper in a console window" << std::endl;
			std::exit(EXIT_FAILURE);
		}
		if (rec.EventType != KEY_EVENT || !rec.Event.KeyEvent.bKeyDown)
			continue;

		switch (rec.Event.KeyEvent.wVirtualKeyCode)
		{
		case VK_UP:
			return K_UP;
		case VK_DOWN:
			return K_DOWN;
		case VK_LEFT:
			return K_LEFT;
		case VK_RIGHT:
			return K_RIGHT;
		}

		char c = rec.Event.KeyEvent.uChar.AsciiChar;
		if (c == '\r')
			return K_ENTER;
		if (c)
			return c;
	}
}

#else

void restoreConsole()
{
	std::cout << show_cursor << std::flush;
}

void signalHandler(int sig)
{
	//only async-signal-safe calls in here, so write() instead of std::cout
	ssize_t written = write(STDOUT_FILENO, show_cursor.data(), show_cursor.size());
	(void)written;
	std::signal(sig, SIG_DFL);
	std::raise(sig);
}

//shows the cursor again on exit, also when the game is ended with Ctrl+C
void setupConsole()
{
	std::atexit(restoreConsole);
	std::signal(SIGINT, signalHandler);
	std::signal(SIGTERM, signalHandler);
}

char getch()
{
	char buf = 0;
	struct termios old = {0};
	if (tcgetattr(0, &old) < 0)
		perror("tcsetattr()");
	old.c_lflag &= ~ICANON;
	old.c_lflag &= ~ECHO;
	old.c_cc[VMIN] = 1;
	old.c_cc[VTIME] = 0;
	if (tcsetattr(0, TCSANOW, &old) < 0)
		perror("tcsetattr ICANON");
	if (read(0, &buf, 1) < 0)
		perror("read()");
	old.c_lflag |= ICANON;
	old.c_lflag |= ECHO;
	if (tcsetattr(0, TCSADRAIN, &old) < 0)
		perror("tcsetattr ~ICANON");
	return (buf);
}

#endif

//clears the whole screen, used when switching to another screen
void clearScreen()
{
	std::cout << "\033[2J" << cursor_home;
}

KEY getKey()
{
	char c = getch();
	c = (c == K_ESC) ? getch() : c;
	c = (c == K_BRAC_OPEN) ? getch() : c;
	return c;
}
