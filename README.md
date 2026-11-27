# The Locker Heist (CL1004 - OOP Semester Project)

A console detective game written in C++ using OOP concepts.
Visit 7 locations and interview 8 people, collect letters, place them on a
Scrabble board, form two words and accuse the right culprit.

## Team
- Abeeha Naseem (25F-0044)
- [Student 2 name] ([roll no])
- [Student 3 name] ([roll no])

## Files
| File | Purpose |
|------|---------|
| heist.h | All declarations (structs, enums, exceptions, template, classes) |
| heist.cpp | All definitions |
| main.cpp | Starts the GameEngine and catches all exceptions |
| characters.txt, locations.txt, clue.txt, rules.txt, about.txt | Game data |
| leader/scoreBoard.txt | Saved results (folder `leader` must exist) |

## Build and run
**Visual Studio:** create an empty C++ console project, add the three files, build, then
make sure all `.txt` files and the `leader` folder are in the project's working directory
(the same folder as the `.vcxproj`, or set Debugging > Working Directory).

**g++:** `g++ -o heist main.cpp heist.cpp` then `./heist`

## Design choices / deviations from the manual
1. **Wrong step** = invalid move (interview refused for low credibility, accusing before both
   words are solved, wrong accusation, forming a word before its row is full): -5 credibility
   and one turn. **Wrong word**: -10 credibility and one turn. Typing mistakes in menus cost nothing.
2. A wrong word returns to the Game Menu; the player picks "Form a Word" again.
3. Accusing is only allowed after **both words are solved** (as in the sample output).
4. Quit returns to the Main Menu without saving a score.
5. The sample characters.txt has 8 rows (victim + 7 suspects); we use all 8.
   Roles are written `Partner_1` / `Partner_2` in the files.
6. Overloaded `<<` is provided for Tile, Character, Location and Scrabble (insertion only).
7. Letters in each rack are kept sorted by board position so `rack1 + rack2` gives the readable clue.

## Known limitations
- Names cannot contain the `|` symbol (it separates fields in the files).
- Data files must keep the exact column order; a wrong format gives a "corrupted" error.
- The culprit is picked randomly, so the same game cannot be replayed.
- Console only, no colours or saved games in the middle of a play.
