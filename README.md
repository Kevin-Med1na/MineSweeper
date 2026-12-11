[![Run on Repl.it](https://repl.it/badge/github/unknownblueguy6/MineSweeper)](https://repl.it/github/unknownblueguy6/MineSweeper)

# MineSweeper

Command Line version of MineSweeper for Unix-like systems (GNU/Linux, macOS, BSD) and Windows.

<p align="center">
    <img align="center" src="assets/demo.gif"></img>
</p>

## Prerequisites
1. C++11 compiler


## Installation

1. Clone the repo.

```bash
$ git clone https://github.com/unknownblueguy6/MineSweeper.git
```

2. cd to the MineSweeper folder, and then build it using the Makefile.
   
   (Change the compiler in the Makefile, if required. Default compiler is g++)
   
```bash
$ cd MineSweeper
$ make
```

3. Run it.

```bash
$ ./mine
```

### Windows

Windows 10 or later is required. Windows Terminal is recommended, as the fonts of the classic console window lack some of the symbols used by the game (▶ and ✸).

With MinGW-w64 (e.g. from [MSYS2](https://www.msys2.org/)), the Makefile builds `mine.exe`:

```bat
> cd MineSweeper
> mingw32-make
> mine.exe
```

With MSVC, from a Developer Command Prompt (`/utf-8` is needed for the box drawing characters):

```bat
> cl /EHsc /utf-8 source\mine.cpp /Fe:mine.exe
```

## TODO:

1. Update the gif with new controls
