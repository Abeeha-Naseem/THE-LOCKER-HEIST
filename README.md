# The Locker Heist

A detective game that runs in the console, written in C++ for our CL1004 (Object Oriented Programming) semester project.

You play a private detective. A locker was robbed during a party at a rich business owner's cottage, and one of the eight people there is the culprit. You visit 7 locations and interview 8 people. Each one gives you a letter and its place on a Scrabble board. When both rows are full you form the two words, and together they point to the culprit's role. Then you accuse the right person before your credibility or turns run out.

## Team
- Abeeha Naseem (25F-0044)
- Talia Masood (25F-0025)

Lab Instructor: Mr. Mozeb Ahmed Khan
Section: [your section] | Group #: [your group number]

## What is in this repo
| File | What it does |
|------|--------------|
| `heist.h` | Declarations of all structs, enums, exceptions, the template and the classes |
| `heist.cpp` | The code of all those classes |
| `main.cpp` | Starts the game engine and catches every exception |
| `characters.txt`, `locations.txt`, `clue.txt` | Game data (people, places, letters and words) |
| `rules.txt` | Max turns, starting credibility and penalties |
| `about.txt` | Info about the team and the game |
| `leader/scoreBoard.txt` | Saved results of old games |

Keep the `.txt` files and the `leader` folder in the same folder as the program, or the game will say a file was not found.

## How to run it

**Mac or Linux (Terminal or VS Code terminal):**
```
g++ -std=c++11 -o heist main.cpp heist.cpp
./heist
```

**Windows with g++:**
```
g++ -std=c++11 -o heist main.cpp heist.cpp
heist.exe
```

**Visual Studio:** make an empty C++ console project, add the three code files, build and run. Set the working directory to the folder that has the `.txt` files.

## How to play
1. Choose **New Game** and type a name (spaces are changed to `_` or `.`).
2. Visit locations and interview people to collect letters. Each letter goes on the board by itself.
3. Viewing the board is free. Every other action uses one turn.
4. When a row is full, choose **Form a Word** and type it. Once both words are right, the culprit's role is shown.
5. Choose **Accuse a Suspect**. The right person wins the game.

Some people refuse to talk if your credibility is too low (Victim 80, Child 75, Partners 50, PA 35). House help can always be interviewed.

## Rules we followed
- 25 turns, 100 starting credibility.
- Wrong word: -10 credibility. Wrong step: -5 credibility.
- You lose when credibility reaches 0 or the turns finish.
- Results are saved in `leader/scoreBoard.txt` with the date.

## Things we decided ourselves
The manual did not say these, so we picked them:
- A wrong step means an invalid move: interviewing someone you are not allowed to, accusing too early, accusing the wrong person, or forming a word before the row is full. It costs 5 credibility and one turn.
- A wrong word costs 10 credibility and one turn, and then you go back to the game menu to try again.
- Typing mistakes in menus cost nothing.
- You can only accuse after both words are solved.
- Quit takes you back to the main menu and does not save a score.
- Roles are written as `Partner_1` and `Partner_2` in the data files so they have no spaces.

## Known limitations
- Names cannot contain the `|` symbol because it separates the fields in the text files.
- The data files must keep their column order, otherwise the game shows a "corrupted file" error.
- The culprit is picked randomly, so a game cannot be saved in the middle or replayed.
- It is console only, with no colours or graphics.