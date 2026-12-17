===========================================================================
Board Games Arena - CS213 Object Oriented Programming
Faculty of Computers & Artificial Intelligence - Cairo University
===========================================================================

Project: Assignment 3 - Part 2 (Board Games + Qt GUI)
Course Instructor: Dr. Mohammad El-Ramly
Date: December 2026

Team Members:
1. Ibrahim Wael Ibrahim (ID: 20251004) - Section: S5/S6
2. Gana Hassan Mahdy (ID: 20251092) - Section: S5/S6
3. Salma Ahmed Elsaied (ID: 20251190) - Section: S5/S6
4. Mohamed Amgad Ahmed (ID: 20251326) - Section: S5/S6

---------------------------------------------------------------------------
1. Environment and Tools Used
---------------------------------------------------------------------------
* IDE: CLion
* Framework: Qt 6
* Build System: CMake
* Compiler: Any C++17-capable compiler supported by Qt 6
  (e.g., MinGW 64-bit, MSVC, or GCC)
* Additional Libraries: None. Everything else uses the C++ standard library.

---------------------------------------------------------------------------
2. Project Structure
---------------------------------------------------------------------------
The project directory contains the following source files. The game logic
(board classes) is separated from the user interface (console and Qt GUI).

GUI layer:
* A3_S5-S6_Part2_Esraa_20251004-20251092-20251190-20251326.cpp: The entry
  point (main) of the application. Holds the game menu.
* mainwindow.h / mainwindow.cpp: The Qt window. Shows the main menu, draws
  the boards, and displays the turn, series score, timer and move history.

Framework:
* BoardGame_Framework.h: The shared framework (bgf) with the Board, Player,
  Move, UI, ConsoleUI, RandomPlayer and GameEngine classes.

Game layer (each game has its own board class and console UI class):
* Memory_Game.h / Memory_Game.cpp: Memory Tic-Tac-Toe.
* infinite_XO.h / infinite_XO.cpp: Infinity Tic-Tac-Toe.
* Numerical_Game.h / Numerical_Game.cpp: Numerical Tic-Tac-Toe.
* SUS_Game.h / SUS_Game.cpp: SUS.
* Fourinarow.h / Fourinarow.cpp: Four-in-a-Row.
* FiveByFive_Game.h / FiveByFive_Game.cpp: 5x5 Tic-Tac-Toe.
* WordBoard_Game.h / WordBoard_Game.cpp: Word Tic-Tac-Toe.
* Misere_Game.h / Misere_Game.cpp: Misere Tic-Tac-Toe.
* Diamond_Game.h / Diamond_Game.cpp: Diamond Tic-Tac-Toe.
* FourByFour_Game.h / FourByFour_Game.cpp: 4x4 Moving Tic-Tac-Toe.
* Pyramid_Game.h / Pyramid_Game.cpp: Pyramid Tic-Tac-Toe.

Data and build files:
* dic.txt: The dictionary used by Word Tic-Tac-Toe.
* CMakeLists.txt: The CMake project configuration file.

---------------------------------------------------------------------------
3. Setup and Execution Instructions
---------------------------------------------------------------------------
Follow these steps to compile and run the application using CLion:

Step 1: Open the Project
1. Extract the zip file to a folder (use a path without special
   characters if possible).
2. Launch CLion and select "File" -> "Open...".
3. Select the extracted folder (the one containing "CMakeLists.txt").
4. Make sure the CMake profile can find your Qt 6 kit. If it cannot, add
   -DCMAKE_PREFIX_PATH=<path-to-your-Qt-6-kit> to the CMake options.

Step 2: Build the Project
1. Click the "Build" button (the hammer icon) or press Ctrl+F9.
2. Check the build output and make sure there are no errors.

Step 3: Run the Application
1. Click the "Run" button (the green play icon) or press Shift+F10.
2. Keep dic.txt where the program can read it (needed for Word
   Tic-Tac-Toe).

---------------------------------------------------------------------------
4. How to Use the Application
---------------------------------------------------------------------------
1. Window Layout:
   - Main menu, "Board Games Arena": one button for each of the 11 games.
   - Game screen: turn indicator, series score and timer at the top, the
     board in the middle, and the move history on the right.
   - "Back to Menu" returns to the main menu. "Play Again" starts a new
     match.

2. Playing a Game:
   - Each player can be Human or Random Computer.
   - In most games, click an empty cell to place your mark.
   - Numerical and Word Tic-Tac-Toe: select a number or letter first, then
     click a highlighted cell.
   - Four-in-a-Row: click a column.
   - 4x4 Moving Tic-Tac-Toe: click your token, then a highlighted cell.

3. Console Input:
   - Enter the row and column of the cell (numbering starts at 0).
   - Numerical and Word games also ask for the number or letter.
   - Four-in-a-Row asks for the column only.
   - 4x4 Moving asks for the source cell and the destination cell.

4. Supported Games:
   Memory          Three in a row; marks are hidden as ?
   Infinity        Three in a row; only 6 marks stay on the board
   Numerical       A line of three numbers with a sum of 15
   SUS             Most S-U-S sequences
   Four-in-a-Row   Four connected marks on a 6x7 board
   5x5             Most three-in-a-row sequences after 24 moves
   Word            Form a three-letter English word
   Misere          Making three in a row loses
   Diamond         A line of 3 and a line of 4 in different directions
   4x4 Moving      Move tokens to get three in a row
   Pyramid         Three in a row inside the pyramid

5. Example (Numerical Tic-Tac-Toe):
   A row holds 5 (Player 1) and 4 (Player 2). Then Player 2 places 6 in the
   third cell of the same row.
   -> 5 + 4 + 6 = 15, so Player 2 wins.
