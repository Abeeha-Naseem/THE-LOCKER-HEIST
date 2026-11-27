// =====================================================================
//  heist.h  -  THE LOCKER HEIST (header file)
//  CL1004 Object Oriented Programming - Semester Project
//
//  This file only DECLARES things (interface).
//  The actual code (definitions) is written in heist.cpp
//  and the game is started from main.cpp
// =====================================================================
#ifndef HEIST_H
#define HEIST_H

#include <iostream>
#include <string>
using namespace std;

// ---------------------------------------------------------------------
//  MODULE 1 : Enums and Structs
// ---------------------------------------------------------------------

// Enums give readable names to numbers, so we write WORD_1 instead of 0.
enum WordRow { WORD_1, WORD_2 };                           // which row of the board
enum GameState { STATE_MENU, STATE_PLAYING, STATE_WON, STATE_LOST, STATE_EXIT };
enum MenuChoice { MENU_NEW_GAME = 1, MENU_LEADERBOARD, MENU_ABOUT, MENU_RULES, MENU_EXIT };

// Structs are used to keep small related data together in one package.

// One square of the Scrabble board (or rack)
struct Tile {
    char tileLetter;   // the letter on the tile
    bool filled;       // true when a letter has been placed
    Tile() { tileLetter = ' '; filled = false; }
};

// A clue carries one letter + its board position from a Location/Character to the Scrabble board
struct Clue {
    char clueLetter;
    int cluePosition;      // 1-based position in the word
    WordRow clueRow;       // Word 1 or Word 2
    Clue() { clueLetter = ' '; cluePosition = 0; clueRow = WORD_1; }
};

// One place in the cottage
struct Location {
    string locName;
    char letterClueLoc;    // letter hidden in this place
    int boardPosLoc;       // where that letter goes on the board
    WordRow locRow;        // always Word 1 for locations
    bool locSearchFlag;    // true once the detective searched it
    Location() {
        locName = "";
        letterClueLoc = ' ';
        boardPosLoc = 0;
        locRow = WORD_1;
        locSearchFlag = false;
    }
};

// Comparison of two clues (letter, position and row must all match)
bool operator==(const Clue& first, const Clue& second);

// Printing of a Tile and a Location with cout
ostream& operator<<(ostream& out, const Tile& tile);
ostream& operator<<(ostream& out, const Location& place);

// ---------------------------------------------------------------------
//  MODULE 7 : Exception handling
//  GameException is the parent of every error in the game.
//  penaltyKind tells the game engine if the player should lose credibility.
// ---------------------------------------------------------------------
class GameException {
protected:
    string message;
    int penaltyKind;
public:
    static const int NO_PENALTY = 0;   // just a mistake in typing, no punishment
    static const int WRONG_STEP = 1;   // invalid move: lose credibility (and a turn)
    static const int WRONG_WORD = 2;   // wrong word typed: lose more credibility

    GameException(string msg, int kind = NO_PENALTY) {
        message = msg;
        penaltyKind = kind;
    }
    virtual ~GameException() {}
    string getMessage() const { return message; }
    int getPenaltyKind() const { return penaltyKind; }
};

// Errors that do NOT cost credibility
class InvalidInputException : public GameException {
public:
    InvalidInputException(string msg) : GameException(msg, NO_PENALTY) {}
};
class InvalidPositionException : public GameException {
public:
    InvalidPositionException(string msg) : GameException(msg, NO_PENALTY) {}
};
class SlotFilledException : public GameException {
public:
    SlotFilledException(string msg) : GameException(msg, NO_PENALTY) {}
};
class WrongLetterException : public GameException {
public:
    WrongLetterException(string msg) : GameException(msg, NO_PENALTY) {}
};
class RackFullException : public GameException {
public:
    RackFullException(string msg) : GameException(msg, NO_PENALTY) {}
};
class RackEmptyException : public GameException {
public:
    RackEmptyException(string msg) : GameException(msg, NO_PENALTY) {}
};
class FileException : public GameException {
public:
    FileException(string msg) : GameException(msg, NO_PENALTY) {}
};

// Errors that are a "wrong step" (-5 credibility, uses a turn)
class InvalidMoveException : public GameException {
public:
    InvalidMoveException(string msg) : GameException(msg, WRONG_STEP) {}
};
class LowCredibilityException : public GameException {
public:
    LowCredibilityException(string who, int needed);
};
class WrongAccusationException : public GameException {
public:
    WrongAccusationException(string who);
};
class WordNotCompleteException : public GameException {
public:
    WordNotCompleteException(string msg) : GameException(msg, WRONG_STEP) {}
};

// Wrong word typed (-10 credibility)
class InvalidWordException : public GameException {
public:
    InvalidWordException(string msg) : GameException(msg, WRONG_WORD) {}
};

// ---------------------------------------------------------------------
//  Small helper functions (written by us, no library tricks)
// ---------------------------------------------------------------------
bool stringToInt(const string& text, int& number);   // "25" -> 25, false if not a number
string intToString(int number);                      // 25 -> "25"
string toUpperCase(string text);
string trimText(string text);                        // remove spaces at both ends
string padRight(string text, int width);             // add spaces to make columns
string prettyName(string name);                      // Bedroom_1 -> Bedroom 1
string getTodayDate();                               // dd-mm-yy
int splitLine(const string& line, string parts[], int maxParts);  // split on '|'
string readLine();                                   // read one line from keyboard
int readNumber(const string& prompt, int minValue, int maxValue);
bool askYesNo(const string& prompt);
void clearScreen();
void waitForEnter();

// ---------------------------------------------------------------------
//  MODULE 8 : Template - our own dynamic array
//  Replaces the raw "new T[]" code that used to be inside the classes.
// ---------------------------------------------------------------------
template <class T>
class DynamicArray {
private:
    T* data;
    int size;
public:
    DynamicArray(int newSize = 0) {
        if (newSize > 0) {
            size = newSize;
            data = new T[size]();
        } else {
            size = 0;
            data = nullptr;
        }
    }

    // Deep copy: we make our own new array and copy every element
    DynamicArray(const DynamicArray& other) {
        size = other.size;
        if (size > 0) {
            data = new T[size];
            for (int i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        } else {
            data = nullptr;
        }
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) {
            return *this;            // assigning to itself, nothing to do
        }
        delete[] data;               // free the old memory first
        size = other.size;
        if (size > 0) {
            data = new T[size];
            for (int i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        } else {
            data = nullptr;
        }
        return *this;
    }

    ~DynamicArray() { delete[] data; }

    // [] with a safety check so we never go outside the array
    T& operator[](int index) {
        if (index < 0 || index >= size) {
            throw InvalidPositionException("Array index is out of range.");
        }
        return data[index];
    }
    const T& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw InvalidPositionException("Array index is out of range.");
        }
        return data[index];
    }

    int getSize() const { return size; }
};

// ---------------------------------------------------------------------
//  MODULE 5 : TileRack - the detective's rack where collected letters are kept
// ---------------------------------------------------------------------
class TileRack {
private:
    DynamicArray<Tile> tiles;      // the letters
    DynamicArray<int> positions;   // board position of each letter
    int count;                     // how many letters are stored now
    int capacity;

    void appendTile(char letter, int position);   // add at the end (used by operator+)
public:
    TileRack(int rackCapacity = 8);
    TileRack(const TileRack& other);               // deep copy
    TileRack& operator=(const TileRack& other);    // deep copy

    void addTile(char letter, int position);       // keeps rack sorted by position
    char removeTile(char letter);
    void clear();
    int getCount() const;
    bool isFull() const;
    bool isEmpty() const;
    string getLettersAsString() const;             // letters only, e.g. "LOOTERS"
    void display() const;                          // letters with positions

    // MODULE 11 : merge two racks, with a space in between, into one clue
    TileRack operator+(const TileRack& other) const;
};

// ---------------------------------------------------------------------
//  MODULE 4 : Scrabble board (two rows: 7 slots and 8 slots)
// ---------------------------------------------------------------------
class Scrabble {
private:
    DynamicArray<Tile> row1;       // Word 1 -> 7 slots
    DynamicArray<Tile> row2;       // Word 2 -> 8 slots
    string word1;                  // correct words (from clue.txt)
    string word2;

    friend ostream& operator<<(ostream& out, const Scrabble& board);
public:
    static const int WORD1_LENGTH = 7;
    static const int WORD2_LENGTH = 8;

    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);

    void loadWords(string firstWord, string secondWord);
    void placeLetter(const Clue& clue);
    bool isRowComplete(WordRow row) const;
    bool checkWord(WordRow row, const string& guess) const;
};
ostream& operator<<(ostream& out, const Scrabble& board);

// ---------------------------------------------------------------------
//  MODULE 4 : Cottage - holds the 7 locations
// ---------------------------------------------------------------------
class Cottage {
private:
    DynamicArray<Location> locations;
public:
    static const int LOCATION_COUNT = 7;

    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);

    void loadFromFile(const string& fileName, int culpritIndex);
    Clue searchLocation(int index);              // marks it searched and returns its clue
    bool isSearched(int index) const;
    int getLocationCount() const;
    string getLocationName(int index) const;
    void displayLocations() const;
};

// ---------------------------------------------------------------------
//  MODULE 3 + 9 : Characters (abstract base class + derived classes)
// ---------------------------------------------------------------------
class Character {
protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;
    bool interviewed;

    friend class GameEngine;       // MODULE 11 : the engine may touch isCulprit directly
public:
    Character(string name, string role, string nation);
    virtual ~Character();

    virtual void display() const = 0;                 // pure virtual -> Character is abstract
    virtual int getRequiredCredibility() const;       // credibility needed to interview
    virtual Clue giveClue() const;                    // the letter this person gives

    string getName() const;
    string getRole() const;
    string getNationality() const;
    bool isInterviewed() const;
    void markInterviewed();

    friend ostream& operator<<(ostream& out, const Character& person);
};
ostream& operator<<(ostream& out, const Character& person);

// The victim: a French business owner, interviewed but NOT a suspect
class Victim : public Character {
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;
public:
    Victim(string name, string nation, char letter, int position);
    virtual void display() const;
    virtual int getRequiredCredibility() const;
    virtual Clue giveClue() const;
};

// The detective is the player
class Detective : public Character {
private:
    int credibility;
    int turns;
    TileRack rackWord1;            // letters collected from locations
    TileRack rackWord2;            // letters collected from people
public:
    Detective();
    void startNewCase(string name, int startCredibility);
    virtual void display() const;

    void loseCredibility(int amount);
    void addTurn();
    int getCredibility() const;
    int getTurns() const;
    void collectClue(const Clue& clue);
    const TileRack& getRack(WordRow row) const;
    void displayRacks() const;
};

// Parent of all seven suspects. Still abstract because display() is not written here.
class Suspect : public Character {
protected:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;
public:
    Suspect(string name, string role, string nation, char letter, int position);
    virtual Clue giveClue() const;
};

// "virtual" inheritance below solves the diamond problem for PA
// (PA gets BusinessRelations AND CloseRelations, and both come from Suspect).
class BusinessRelations : virtual public Suspect {
public:
    BusinessRelations(string name, string role, string nation, char letter, int position);
};

class CloseRelations : virtual public Suspect {
public:
    CloseRelations(string name, string role, string nation, char letter, int position);
};

class HouseHelp : public Suspect {
public:
    HouseHelp(string name, string role, string nation, char letter, int position);
};

class Partner : public BusinessRelations {
public:
    Partner(string name, string role, string nation, char letter, int position);
    virtual void display() const;
    virtual int getRequiredCredibility() const;
};

class PA : public BusinessRelations, public CloseRelations {
public:
    PA(string name, string role, string nation, char letter, int position);
    virtual void display() const;
    virtual int getRequiredCredibility() const;
};

class Cook : public HouseHelp {
public:
    Cook(string name, string role, string nation, char letter, int position);
    virtual void display() const;
};

class Guard : public HouseHelp {
public:
    Guard(string name, string role, string nation, char letter, int position);
    virtual void display() const;
};

class Servant : public HouseHelp {
public:
    Servant(string name, string role, string nation, char letter, int position);
    virtual void display() const;
};

class OwnersChild : public CloseRelations {
public:
    OwnersChild(string name, string role, string nation, char letter, int position);
    virtual void display() const;
    virtual int getRequiredCredibility() const;
};

// ---------------------------------------------------------------------
//  MODULE 6 : Leader / Score board (reads and writes leader/scoreBoard.txt)
// ---------------------------------------------------------------------
class ScoreBoard {
private:
    string fileName;
public:
    ScoreBoard(string file = "leader/scoreBoard.txt");
    void addScore(const string& detectiveName, const string& result, int credibility,
                  int turnsLeft, const string& culpritRole);
    void display() const;
};

// ---------------------------------------------------------------------
//  MODULE 12 : GameEngine (Singleton - only one object can ever exist)
//  Composition : GameEngine owns Detective, Cottage, Scrabble, TileRack, Characters
//  Association : GameEngine only USES the ScoreBoard (main owns it)
// ---------------------------------------------------------------------
class GameEngine {
private:
    static GameEngine* instance;       // the one and only engine

    GameEngine();                                      // private constructor
    GameEngine(const GameEngine& other);               // copying is not allowed
    GameEngine& operator=(const GameEngine& other);    // assigning is not allowed

    // --- parts owned by the engine (composition) ---
    Detective detective;
    Cottage cottage;
    Scrabble scrabble;
    TileRack mergedClue;               // Word 1 + Word 2 merged into one clue

    // --- parts only used by the engine (association) ---
    ScoreBoard* scoreBoard;

    // --- the 8 people: victim first, then 7 suspects ---
    static const int PEOPLE_COUNT = 8;
    static const int SUSPECT_COUNT = 7;
    Character* people[8];

    // --- game data ---
    GameState state;
    int culpritIndex;                  // 0..6 -> which suspect is the culprit
    string culpritRole;
    string word1;
    string word2;
    bool word1Solved;
    bool word2Solved;

    // --- rules (loaded from rules.txt) ---
    int maxTurns;
    int startCredibility;
    int wrongStepPenalty;
    int wrongWordPenalty;

    // --- menus and actions ---
    void mainMenuStep();
    void gameStep();
    void startNewGame();
    string readDetectiveName();
    void loadRules();
    void loadClueFile();
    void loadCharacters();
    Character* createCharacter(string name, string role, string nation, char letter, int position);
    void clearPeople();
    Character* findCulprit();

    bool visitLocation();
    bool interviewPerson();
    bool formWord();
    bool accuseSuspect();
    void revealCulprit();

    void showStatus();
    void showGameMenu();
    void showRules();
    void showFile(const string& fileName);
    void checkGameOver();
    void endGame();
public:
    ~GameEngine();
    static GameEngine& getInstance();
    static void destroyInstance();

    void setScoreBoard(ScoreBoard* board);
    GameState getState() const;
    void showWelcome();
    void runStep();                                    // does one step of the game
    void handleException(const GameException& error);  // applies penalties
};

#endif
