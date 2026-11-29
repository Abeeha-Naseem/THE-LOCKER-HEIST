// =====================================================================
//  heist.cpp  -  THE LOCKER HEIST (implementation file)
//  Here we write the code of everything that was declared in heist.h
// =====================================================================
#define _CRT_SECURE_NO_WARNINGS   // stops Visual Studio complaining about localtime()
#include "heist.h"
#include <fstream>
#include <cstdlib>
#include <ctime>

// =====================================================================
//  Helper functions
// =====================================================================

// Turns text like "25" into the number 25. Returns false if it is not a number.
bool stringToInt(const string& text, int& number) {
    int length = (int)text.length();
    int i = 0;
    bool negative = false;

    if (length == 0) {
        return false;
    }
    if (text[0] == '-') {
        negative = true;
        i = 1;
    }
    if (i >= length) {
        return false;            // only a minus sign, no digits
    }

    int result = 0;
    for (; i < length; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;        // found something that is not a digit
        }
        result = result * 10 + (text[i] - '0');
        if (result > 100000) {
            return false;        // too big, also protects from overflow
        }
    }
    number = negative ? -result : result;
    return true;
}

// Turns the number 25 into the text "25"
string intToString(int number) {
    if (number == 0) {
        return "0";
    }
    bool negative = (number < 0);
    if (negative) {
        number = -number;
    }
    string result = "";
    while (number > 0) {
        char digit = (char)('0' + number % 10);
        result = digit + result;
        number = number / 10;
    }
    if (negative) {
        result = "-" + result;
    }
    return result;
}

string toUpperCase(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
    return text;
}

// Removes spaces (and \r from Windows files) at the start and end of a text
string trimText(string text) {
    int start = 0;
    int end = (int)text.length() - 1;
    while (start <= end && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r')) {
        start++;
    }
    while (end >= start && (text[end] == ' ' || text[end] == '\t' || text[end] == '\r')) {
        end--;
    }
    return text.substr(start, end - start + 1);
}

// Adds spaces at the end so that columns line up when printed
string padRight(string text, int width) {
    while ((int)text.length() < width) {
        text += ' ';
    }
    return text;
}

// "Bedroom_1" -> "Bedroom 1"
string prettyName(string name) {
    for (int i = 0; i < (int)name.length(); i++) {
        if (name[i] == '_') {
            name[i] = ' ';
        }
    }
    return name;
}

// Today's date in dd-mm-yy format, like 24-11-26
string getTodayDate() {
    time_t now = time(0);
    tm* t = localtime(&now);
    string day = intToString(t->tm_mday);
    string month = intToString(t->tm_mon + 1);
    string year = intToString(t->tm_year % 100);
    if (day.length() < 2) day = "0" + day;
    if (month.length() < 2) month = "0" + month;
    if (year.length() < 2) year = "0" + year;
    return day + "-" + month + "-" + year;
}

// Splits "Mr.Enzo|Cook|Italian" into parts[0]="Mr.Enzo", parts[1]="Cook", ...
// Returns how many fields the line really had.
int splitLine(const string& line, string parts[], int maxParts) {
    int count = 0;
    string current = "";
    for (int i = 0; i < (int)line.length(); i++) {
        char c = line[i];
        if (c == '\r' || c == '\n') {
            continue;
        }
        if (c == '|') {
            if (count < maxParts) {
                parts[count] = trimText(current);
            }
            count++;
            current = "";
        } else {
            current += c;
        }
    }
    if (count < maxParts) {
        parts[count] = trimText(current);
    }
    count++;
    return count;
}

// Reads one line from the keyboard.
string readLine() {
    string line;
    if (!getline(cin, line)) {
        // keyboard input was closed (Ctrl+Z / Ctrl+D), so we stop the program nicely
        cout << "\nInput closed. Exiting game." << endl;
        exit(0);
    }
    return trimText(line);
}

// Asks for a number between minValue and maxValue.
// Throws InvalidInputException when the player types something wrong.
int readNumber(const string& prompt, int minValue, int maxValue) {
    cout << prompt;
    string line = readLine();
    int number = 0;
    if (!stringToInt(line, number)) {
        throw InvalidInputException("Please enter a number from the menu.");
    }
    if (number < minValue || number > maxValue) {
        throw InvalidInputException("That number is not in the menu. Choose between " +
                                    intToString(minValue) + " and " + intToString(maxValue) + ".");
    }
    return number;
}

// Keeps asking until the player types Y or N
bool askYesNo(const string& prompt) {
    while (true) {
        cout << prompt;
        string answer = readLine();
        if (answer == "Y" || answer == "y") {
            return true;
        }
        if (answer == "N" || answer == "n") {
            return false;
        }
        cout << "Please type Y or N." << endl;
    }
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void waitForEnter() {
    cout << "Press Enter to continue...";
    readLine();
}

// =====================================================================
//  Structs: operators
// =====================================================================

// Two clues are equal only if letter, position and row are all the same
bool operator==(const Clue& first, const Clue& second) {
    return first.clueLetter == second.clueLetter &&
           first.cluePosition == second.cluePosition &&
           first.clueRow == second.clueRow;
}

ostream& operator<<(ostream& out, const Tile& tile) {
    if (tile.filled) {
        out << "[" << tile.tileLetter << "]";
    } else {
        out << "[ ]";
    }
    return out;
}

ostream& operator<<(ostream& out, const Location& place) {
    out << prettyName(place.locName);
    if (place.locSearchFlag) {
        out << " - Searched";
    } else {
        out << " - NOT Searched";
    }
    return out;
}

// =====================================================================
//  Exceptions that need a longer message
// =====================================================================
LowCredibilityException::LowCredibilityException(string who, int needed)
    : GameException(who + " refuses to talk to you. Your credibility must be at least " +
                    intToString(needed) + ".", WRONG_STEP) {
}

WrongAccusationException::WrongAccusationException(string who)
    : GameException(who + " is innocent! Your accusation was wrong.", WRONG_STEP) {
}

// =====================================================================
//  TileRack
// =====================================================================

/* ---- OLD VERSION (raw DMA, before templates) - kept as a comment ----
TileRack::TileRack(int rackCapacity) {
    capacity = rackCapacity;
    count = 0;
    tiles = new Tile[capacity];
    positions = new int[capacity];
}
TileRack::~TileRack() {
    delete[] tiles;
    delete[] positions;
}
----------------------------------------------------------------------- */

TileRack::TileRack(int rackCapacity) : tiles(rackCapacity), positions(rackCapacity) {
    capacity = rackCapacity;
    count = 0;
}

// Copy constructor: DynamicArray copies make deep copies for us
TileRack::TileRack(const TileRack& other) : tiles(other.tiles), positions(other.positions) {
    capacity = other.capacity;
    count = other.count;
}

TileRack& TileRack::operator=(const TileRack& other) {
    if (this == &other) {
        return *this;
    }
    tiles = other.tiles;
    positions = other.positions;
    capacity = other.capacity;
    count = other.count;
    return *this;
}

// Puts the letter at the end without sorting (only used inside operator+)
void TileRack::appendTile(char letter, int position) {
    if (count >= capacity) {
        throw RackFullException("The rack is full.");
    }
    tiles[count].tileLetter = letter;
    tiles[count].filled = true;
    positions[count] = position;
    count++;
}

// Adds a letter and keeps the rack sorted by board position,
// so the rack always shows the word in the right order.
void TileRack::addTile(char letter, int position) {
    if (position < 1) {
        throw InvalidPositionException("Tile position must be positive.");
    }
    if (count >= capacity) {
        throw RackFullException("The rack is full, no more letters can be added.");
    }
    int i = count;
    while (i > 0 && positions[i - 1] > position) {
        tiles[i] = tiles[i - 1];
        positions[i] = positions[i - 1];
        i--;
    }
    tiles[i].tileLetter = letter;
    tiles[i].filled = true;
    positions[i] = position;
    count++;
}

// Removes the first tile with this letter and returns the letter
char TileRack::removeTile(char letter) {
    if (count == 0) {
        throw RackEmptyException("The rack is empty, nothing to remove.");
    }
    int found = -1;
    for (int i = 0; i < count; i++) {
        if (tiles[i].tileLetter == letter) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        throw WrongLetterException("That letter is not in the rack.");
    }
    for (int i = found; i < count - 1; i++) {   // shift everything left
        tiles[i] = tiles[i + 1];
        positions[i] = positions[i + 1];
    }
    count--;
    tiles[count] = Tile();
    positions[count] = 0;
    return letter;
}

void TileRack::clear() {
    for (int i = 0; i < capacity; i++) {
        tiles[i] = Tile();
        positions[i] = 0;
    }
    count = 0;
}

int TileRack::getCount() const { return count; }
bool TileRack::isFull() const { return count == capacity; }
bool TileRack::isEmpty() const { return count == 0; }

string TileRack::getLettersAsString() const {
    string result = "";
    for (int i = 0; i < count; i++) {
        result += tiles[i].tileLetter;
    }
    return result;
}

// Shows letters with their positions, like:  L(1) O(2) O(3)
void TileRack::display() const {
    if (count == 0) {
        cout << "(empty)" << endl;
        return;
    }
    for (int i = 0; i < count; i++) {
        cout << tiles[i].tileLetter << "(" << positions[i] << ") ";
    }
    cout << endl;
}

// rackA + rackB gives one new rack:  letters of A, then a space, then letters of B
TileRack TileRack::operator+(const TileRack& other) const {
    TileRack merged(count + 1 + other.count);
    for (int i = 0; i < count; i++) {
        merged.appendTile(tiles[i].tileLetter, positions[i]);
    }
    merged.appendTile(' ', 0);                    // the space between the two words
    for (int i = 0; i < other.count; i++) {
        merged.appendTile(other.tiles[i].tileLetter, other.positions[i]);
    }
    return merged;
}

// =====================================================================
//  Scrabble board
// =====================================================================

/* ---- OLD VERSION (jagged raw DMA, before templates) - kept as a comment ----
Scrabble::Scrabble() {
    board = new Tile*[2];
    board[0] = new Tile[7];      // row 1 -> 7 slots
    board[1] = new Tile[8];      // row 2 -> 8 slots
}
Scrabble::~Scrabble() {
    delete[] board[0];
    delete[] board[1];
    delete[] board;
}
------------------------------------------------------------------------------ */

Scrabble::Scrabble() : row1(WORD1_LENGTH), row2(WORD2_LENGTH) {
    word1 = "";
    word2 = "";
}

Scrabble::Scrabble(const Scrabble& other) : row1(other.row1), row2(other.row2) {
    word1 = other.word1;
    word2 = other.word2;
}

Scrabble& Scrabble::operator=(const Scrabble& other) {
    if (this == &other) {
        return *this;
    }
    row1 = other.row1;
    row2 = other.row2;
    word1 = other.word1;
    word2 = other.word2;
    return *this;
}

// Stores the two correct words and gives us two fresh empty rows
void Scrabble::loadWords(string firstWord, string secondWord) {
    if ((int)firstWord.length() != WORD1_LENGTH || (int)secondWord.length() != WORD2_LENGTH) {
        throw FileException("clue.txt is corrupted: Word 1 needs 7 letters and Word 2 needs 8 letters.");
    }
    word1 = toUpperCase(firstWord);
    word2 = toUpperCase(secondWord);
    row1 = DynamicArray<Tile>(WORD1_LENGTH);
    row2 = DynamicArray<Tile>(WORD2_LENGTH);
}

// Puts a collected letter on the board at its position
void Scrabble::placeLetter(const Clue& clue) {
    DynamicArray<Tile>& row = (clue.clueRow == WORD_1) ? row1 : row2;
    const string& target = (clue.clueRow == WORD_1) ? word1 : word2;

    // 1) is the position valid?
    if (clue.cluePosition < 1 || clue.cluePosition > row.getSize()) {
        throw InvalidPositionException("That board position does not exist.");
    }
    int index = clue.cluePosition - 1;

    // 2) is the slot still empty?
    if (row[index].filled) {
        throw SlotFilledException("That slot on the board is already filled.");
    }

    // 3) is it the right letter for this position? (compare using operator==)
    Clue expected;
    expected.clueLetter = target[index];
    expected.cluePosition = clue.cluePosition;
    expected.clueRow = clue.clueRow;
    if (!(clue == expected)) {
        throw WrongLetterException("This letter does not belong at that position.");
    }

    row[index].tileLetter = clue.clueLetter;
    row[index].filled = true;
}

bool Scrabble::isRowComplete(WordRow row) const {
    const DynamicArray<Tile>& chosen = (row == WORD_1) ? row1 : row2;
    for (int i = 0; i < chosen.getSize(); i++) {
        if (!chosen[i].filled) {
            return false;
        }
    }
    return true;
}

bool Scrabble::checkWord(WordRow row, const string& guess) const {
    const string& target = (row == WORD_1) ? word1 : word2;
    return toUpperCase(guess) == target;
}

// Prints the board:   Word 1: [L] [O] [ ] ...
ostream& operator<<(ostream& out, const Scrabble& board) {
    out << "Scrabble:" << endl;
    out << "  Word 1: ";
    for (int i = 0; i < board.row1.getSize(); i++) {
        out << board.row1[i] << " ";
    }
    if (board.isRowComplete(WORD_1)) out << " -> COMPLETE";
    out << endl;

    out << "  Word 2: ";
    for (int i = 0; i < board.row2.getSize(); i++) {
        out << board.row2[i] << " ";
    }
    if (board.isRowComplete(WORD_2)) out << " -> COMPLETE";
    out << endl;
    return out;
}

// =====================================================================
//  Cottage
// =====================================================================

/* ---- OLD VERSION (raw DMA, before templates) - kept as a comment ----
Cottage::Cottage() {
    locations = new Location[7];
}
Cottage::~Cottage() {
    delete[] locations;
}
----------------------------------------------------------------------- */

Cottage::Cottage() : locations(LOCATION_COUNT) {
}

Cottage::Cottage(const Cottage& other) : locations(other.locations) {
}

Cottage& Cottage::operator=(const Cottage& other) {
    if (this != &other) {
        locations = other.locations;
    }
    return *this;
}

// Reads locations.txt. For the chosen culprit we pick the matching letter column.
// Line format:  Place|W1Pos|Cook|Guard|Servant|P1|P2|PA|Child
void Cottage::loadFromFile(const string& fileName, int culpritIndex) {
    ifstream file(fileName.c_str());
    if (!file) {
        throw FileException(fileName + " was not found.");
    }

    string line;
    getline(file, line);              // first line is only the heading
    string parts[12];

    for (int i = 0; i < LOCATION_COUNT; i++) {
        if (!getline(file, line)) {
            throw FileException(fileName + " is corrupted: expected 7 locations.");
        }
        int fieldCount = splitLine(line, parts, 12);
        int position = 0;
        if (fieldCount < 9 || !stringToInt(parts[1], position) ||
            position < 1 || position > Scrabble::WORD1_LENGTH ||
            parts[2 + culpritIndex].length() == 0) {
            throw FileException(fileName + " is corrupted at line " + intToString(i + 2) + ".");
        }
        locations[i].locName = parts[0];
        locations[i].letterClueLoc = parts[2 + culpritIndex][0];
        locations[i].boardPosLoc = position;
        locations[i].locRow = WORD_1;
        locations[i].locSearchFlag = false;
    }
}

// Searching marks the place as searched and gives back its clue (letter + position)
Clue Cottage::searchLocation(int index) {
    if (index < 0 || index >= getLocationCount()) {
        throw InvalidPositionException("That location does not exist.");
    }
    locations[index].locSearchFlag = true;
    Clue clue;
    clue.clueLetter = locations[index].letterClueLoc;
    clue.cluePosition = locations[index].boardPosLoc;
    clue.clueRow = locations[index].locRow;
    return clue;
}

bool Cottage::isSearched(int index) const {
    if (index < 0 || index >= getLocationCount()) {
        throw InvalidPositionException("That location does not exist.");
    }
    return locations[index].locSearchFlag;
}

int Cottage::getLocationCount() const {
    return locations.getSize();
}

string Cottage::getLocationName(int index) const {
    if (index < 0 || index >= getLocationCount()) {
        throw InvalidPositionException("That location does not exist.");
    }
    return prettyName(locations[index].locName);
}

void Cottage::displayLocations() const {
    cout << "\n====== Location Menu ======" << endl;
    for (int i = 0; i < getLocationCount(); i++) {
        cout << "[" << i + 1 << "] " << locations[i] << endl;
    }
    cout << "===========================" << endl;
}

// =====================================================================
//  Character and the classes derived from it
// =====================================================================
Character::Character(string name, string role, string nation) {
    characterName = name;
    characterRole = role;
    nationality = nation;
    isCulprit = false;        // the engine sets this to true for the chosen culprit
    interviewed = false;
}

Character::~Character() {
}

int Character::getRequiredCredibility() const { return 0; }
Clue Character::giveClue() const { return Clue(); }       // empty clue by default

string Character::getName() const { return characterName; }
string Character::getRole() const { return characterRole; }
string Character::getNationality() const { return nationality; }
bool Character::isInterviewed() const { return interviewed; }
void Character::markInterviewed() { interviewed = true; }

ostream& operator<<(ostream& out, const Character& person) {
    out << person.characterName << " (" << person.characterRole << ", " << person.nationality << ")";
    return out;
}

// ---------------- Victim ----------------
Victim::Victim(string name, string nation, char letter, int position)
    : Character(name, "Victim", nation) {
    letterClueChar = letter;
    boardPosChar = position;
    clueRowChar = WORD_2;
}

void Victim::display() const {
    cout << *this << endl;
    cout << "  \"I was robbed in my own house! The locker opens only when a book is tilted.\"" << endl;
}

int Victim::getRequiredCredibility() const { return 80; }

Clue Victim::giveClue() const {
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}

// ---------------- Detective ----------------
Detective::Detective()
    : Character("Unknown", "Detective", "Malay"),
      rackWord1(Scrabble::WORD1_LENGTH),
      rackWord2(Scrabble::WORD2_LENGTH) {
    credibility = 100;
    turns = 0;
}

// Resets everything for a fresh game
void Detective::startNewCase(string name, int startCredibility) {
    characterName = name;
    credibility = startCredibility;
    turns = 0;
    rackWord1.clear();
    rackWord2.clear();
}

void Detective::display() const {
    cout << "Detective " << characterName << " | Credibility: " << credibility
         << " | Turns used: " << turns << endl;
}

void Detective::loseCredibility(int amount) {
    credibility = credibility - amount;
    if (credibility < 0) {
        credibility = 0;          // never go below zero
    }
}

void Detective::addTurn() { turns++; }
int Detective::getCredibility() const { return credibility; }
int Detective::getTurns() const { return turns; }

// Puts the letter in the right rack
void Detective::collectClue(const Clue& clue)
 {
    if (clue.clueRow == WORD_1) 
    {
        rackWord1.addTile(clue.clueLetter, clue.cluePosition);
    } 
    else 
    {
        rackWord2.addTile(clue.clueLetter, clue.cluePosition);
    }
}

const TileRack& Detective::getRack(WordRow row) const {
    if (row == WORD_1) {
        return rackWord1;
    }
    return rackWord2;
}

void Detective::displayRacks() const {
    cout << "Rack (locations): ";
    rackWord1.display();
    cout << "Rack (people):    ";
    rackWord2.display();
}

// ---------------- Suspect and its family ----------------
Suspect::Suspect(string name, string role, string nation, char letter, int position)
    : Character(name, role, nation) {
    letterClueChar = letter;
    boardPosChar = position;
    clueRowChar = WORD_2;
}

Clue Suspect::giveClue() const {
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}

// Suspect is a virtual base, so the most derived class (Partner, PA, ...)
// is the one that really builds it. That is why we repeat Suspect(...) in those classes.
BusinessRelations::BusinessRelations(string name, string role, string nation, char letter, int position)
    : Suspect(name, role, nation, letter, position) {
}

CloseRelations::CloseRelations(string name, string role, string nation, char letter, int position)
    : Suspect(name, role, nation, letter, position) {
}

HouseHelp::HouseHelp(string name, string role, string nation, char letter, int position)
    : Suspect(name, role, nation, letter, position) {
}

// ---------------- Partner ----------------
Partner::Partner(string name, string role, string nation, char letter, int position)
    : Suspect(name, role, nation, letter, position),
      BusinessRelations(name, role, nation, letter, position) {
}

void Partner::display() const {
    cout << *this << endl;
    cout << "  \"We were discussing business with the owner. I never left the dining room.\"" << endl;
}

int Partner::getRequiredCredibility() const { return 50; }

// ---------------- PA (the diamond) ----------------
PA::PA(string name, string role, string nation, char letter, int position)
    : Suspect(name, role, nation, letter, position),
      BusinessRelations(name, role, nation, letter, position),
      CloseRelations(name, role, nation, letter, position) {
}

void PA::display() const {
    cout << *this << endl;
    cout << "  \"I know all of the owner's secrets, detective. That is why I hired you.\"" << endl;
}

int PA::getRequiredCredibility() const { return 35; }

// ---------------- House help ----------------
Cook::Cook(string name, string role, string nation, char letter, int position)
    : HouseHelp(name, role, nation, letter, position) {
}

void Cook::display() const {
    cout << *this << endl;
    cout << "  \"I was in the kitchen all night cooking dinner. Ask anyone!\"" << endl;
}

Guard::Guard(string name, string role, string nation, char letter, int position)
    : HouseHelp(name, role, nation, letter, position) {
}

void Guard::display() const {
    cout << *this << endl;
    cout << "  \"I stayed near the gate, but I did hear footsteps upstairs.\"" << endl;
}

Servant::Servant(string name, string role, string nation, char letter, int position)
    : HouseHelp(name, role, nation, letter, position) {
}

void Servant::display() const {
    cout << *this << endl;
    cout << "  \"I was serving tea to the guests. I never went into the study room.\"" << endl;
}

// ---------------- Owner's child ----------------
OwnersChild::OwnersChild(string name, string role, string nation, char letter, int position)
    : Suspect(name, role, nation, letter, position),
      CloseRelations(name, role, nation, letter, position) {
}

void OwnersChild::display() const {
    cout << *this << endl;
    cout << "  \"Please... I was so scared! I stayed in my room the whole time!\"" << endl;
}

int OwnersChild::getRequiredCredibility() const { return 75; }

// =====================================================================
//  ScoreBoard
// =====================================================================
ScoreBoard::ScoreBoard(string file) {
    fileName = file;
}

// Adds one line at the end of the score file
void ScoreBoard::addScore(const string& detectiveName, const string& result, int credibility,
                          int turnsLeft, const string& culpritRole) {
    ofstream file(fileName.c_str(), ios::app);     // ios::app = add to the end
    if (!file) {
        throw FileException("Could not save the score. Make sure the folder 'leader' exists.");
    }
    file << detectiveName << "|" << result << "|" << credibility << "|";
    if (turnsLeft < 10) {
        file << "0";                               // 5 is written as 05
    }
    file << turnsLeft << "|" << culpritRole << "|" << getTodayDate() << endl;
}

// Reads the file and prints every old score as a small table
void ScoreBoard::display() const {
    ifstream file(fileName.c_str());
    if (!file) {
        throw FileException("Score board file (" + fileName + ") was not found.");
    }

    string line;
    if (!getline(file, line)) {
        throw FileException("Score board file is empty or corrupted.");
    }

    cout << "\n=============== LEADER / SCORE BOARD ===============" << endl;
    cout << padRight("Detective", 16) << padRight("Result", 7) << padRight("Cred", 6)
         << padRight("Left", 6) << padRight("Culprit", 12) << "Date" << endl;
    cout << "----------------------------------------------------" << endl;

    string parts[8];
    int rows = 0;
    while (getline(file, line)) {
        if (trimText(line).length() == 0) {
            continue;                              // skip empty lines
        }
        if (splitLine(line, parts, 8) != 6) {
            throw FileException("Score board file is corrupted.");
        }
        cout << padRight(parts[0], 16) << padRight(parts[1], 7) << padRight(parts[2], 6)
             << padRight(parts[3], 6) << padRight(parts[4], 12) << parts[5] << endl;
        rows++;
    }
    if (rows == 0) {
        cout << "No games played yet." << endl;
    }
    cout << "====================================================" << endl;
}

// =====================================================================
//  GameEngine (Singleton)
// =====================================================================
GameEngine* GameEngine::instance = nullptr;

GameEngine::GameEngine()
    : mergedClue(Scrabble::WORD1_LENGTH + 1 + Scrabble::WORD2_LENGTH) {
    scoreBoard = nullptr;
    for (int i = 0; i < PEOPLE_COUNT; i++) {
        people[i] = nullptr;
    }
    state = STATE_MENU;
    culpritIndex = 0;
    culpritRole = "";
    word1 = "";
    word2 = "";
    word1Solved = false;
    word2Solved = false;

    // default rules (used when rules.txt is missing or corrupt)
    maxTurns = 25;
    startCredibility = 100;
    wrongStepPenalty = 5;
    wrongWordPenalty = 10;
}

GameEngine::~GameEngine() {
    clearPeople();
}

// Only one engine is ever made. First call creates it, later calls give the same one.
GameEngine& GameEngine::getInstance() {
    if (instance == nullptr) {
        instance = new GameEngine();
    }
    return *instance;
}

void GameEngine::destroyInstance() {
    delete instance;
    instance = nullptr;
}

void GameEngine::setScoreBoard(ScoreBoard* board) { scoreBoard = board; }
GameState GameEngine::getState() const { return state; }

// Deletes all people from the heap (virtual destructor makes this safe)
void GameEngine::clearPeople() {
    for (int i = 0; i < PEOPLE_COUNT; i++) {
        delete people[i];
        people[i] = nullptr;
    }
}

Character* GameEngine::findCulprit() {
    for (int i = 0; i < PEOPLE_COUNT; i++) {
        if (people[i] != nullptr && people[i]->isCulprit) {   // friend access
            return people[i];
        }
    }
    return nullptr;
}

// Builds the right kind of object for the role written in characters.txt
Character* GameEngine::createCharacter(string name, string role, string nation, char letter, int position) {
    if (role == "Victim")    return new Victim(name, nation, letter, position);
    if (role == "Cook")      return new Cook(name, role, nation, letter, position);
    if (role == "Guard")     return new Guard(name, role, nation, letter, position);
    if (role == "Servant")   return new Servant(name, role, nation, letter, position);
    if (role == "Child")     return new OwnersChild(name, role, nation, letter, position);
    if (role == "Partner_1") return new Partner(name, role, nation, letter, position);
    if (role == "Partner_2") return new Partner(name, role, nation, letter, position);
    if (role == "PA")        return new PA(name, role, nation, letter, position);
    throw FileException("characters.txt has an unknown role: " + role);
}

// ---------------------------------------------------------------------
//  Reading the text files
// ---------------------------------------------------------------------

// rules.txt  ->  Max_Turns=25 ... If anything is wrong we use the default rules.
void GameEngine::loadRules() {
    maxTurns = 25;
    startCredibility = 100;
    wrongStepPenalty = 5;
    wrongWordPenalty = 10;

    ifstream file("rules.txt");
    if (!file) {
        cout << "rules.txt not found. Default rules will be used." << endl;
        return;
    }

    int turns = maxTurns, cred = startCredibility, step = wrongStepPenalty, word = wrongWordPenalty;
    bool fileIsOk = true;
    string line;
    while (getline(file, line)) {
        line = trimText(line);
        if (line.length() == 0) {
            continue;
        }
        string::size_type equalSign = line.find('=');
        if (equalSign == string::npos) {
            fileIsOk = false;
            break;
        }
        string key = trimText(line.substr(0, equalSign));
        string value = trimText(line.substr(equalSign + 1));
        int number = 0;

        if (key == "Max_Turns" || key == "Starting_Credibility" ||
            key == "Every_Wrong_Turn" || key == "Every_Wrong_Word") {
            if (!stringToInt(value, number)) {
                fileIsOk = false;
                break;
            }
            if (number < 0) {
                number = -number;        // the file stores penalties as -5, we keep 5
            }
            if (key == "Max_Turns") turns = number;
            else if (key == "Starting_Credibility") cred = number;
            else if (key == "Every_Wrong_Turn") step = number;
            else word = number;
        }
        // Win_Condition and Lose_Condition are only text, we just show them
    }

    if (!fileIsOk || turns <= 0 || cred <= 0) {
        cout << "rules.txt looks corrupted. Default rules will be used." << endl;
        return;
    }
    maxTurns = turns;
    startCredibility = cred;
    wrongStepPenalty = step;
    wrongWordPenalty = word;
}

// clue.txt -> picks the line of the chosen culprit: Culprit_Role|Word_1|Word_2
void GameEngine::loadClueFile() {
    ifstream file("clue.txt");
    if (!file) {
        throw FileException("clue.txt was not found.");
    }
    string line;
    getline(file, line);                       // heading
    for (int i = 0; i <= culpritIndex; i++) {
        if (!getline(file, line)) {
            throw FileException("clue.txt is corrupted: not enough lines.");
        }
    }
    string parts[5];
    if (splitLine(line, parts, 5) < 3 || parts[0].length() == 0) {
        throw FileException("clue.txt is corrupted.");
    }
    culpritRole = parts[0];
    word1 = toUpperCase(parts[1]);
    word2 = toUpperCase(parts[2]);
}

// characters.txt -> creates the 8 people on the heap and marks the culprit
// Line format: Name|Role|Nationality|W2Pos|Cook|Guard|Servant|P1|P2|PA|Child|isCulprit
void GameEngine::loadCharacters() {
    clearPeople();
    ifstream file("characters.txt");
    if (!file) {
        throw FileException("characters.txt was not found.");
    }
    string line;
    getline(file, line);                       // heading
    string parts[15];

    try {
        for (int i = 0; i < PEOPLE_COUNT; i++) {
            if (!getline(file, line)) {
                throw FileException("characters.txt is corrupted: expected 8 people.");
            }
            int fieldCount = splitLine(line, parts, 15);
            int position = 0;
            if (fieldCount < 12 || !stringToInt(parts[3], position) ||
                parts[4 + culpritIndex].length() == 0) {
                throw FileException("characters.txt is corrupted at line " + intToString(i + 2) + ".");
            }
            // the letter of this person depends on who the culprit is
            char letter = parts[4 + culpritIndex][0];
            people[i] = createCharacter(parts[0], parts[1], parts[2], letter, position);
        }

        if (people[0]->getRole() != "Victim") {
            throw FileException("characters.txt is corrupted: first person must be the Victim.");
        }

        // set isCulprit = true on the matching object
        bool found = false;
        for (int i = 1; i < PEOPLE_COUNT; i++) {
            if (people[i]->getRole() == culpritRole) {
                people[i]->isCulprit = true;
                found = true;
            }
        }
        if (!found) {
            throw FileException("The culprit role " + culpritRole + " was not found in characters.txt.");
        }
    } catch (...) {
        clearPeople();        // do not leave half-built objects behind
        throw;                // pass the error on to main()
    }
}

// Prints a whole text file on the screen (used for about.txt)
void GameEngine::showFile(const string& fileName) {
    ifstream file(fileName.c_str());
    if (!file) {
        throw FileException(fileName + " was not found.");
    }
    string line;
    cout << endl;
    while (getline(file, line)) {
        cout << line << endl;
    }
}

// ---------------------------------------------------------------------
//  Menus
// ---------------------------------------------------------------------
void GameEngine::showWelcome() {
    cout << "======================================================" << endl;
    cout << "                    THE LOCKER HEIST" << endl;
    cout << "        A Detective Game backed by Principles of OOP" << endl;
    cout << "======================================================" << endl;
    cout << "A locker hidden behind a bookshelf in a wealthy owner's" << endl;
    cout << "cottage was robbed during a party. Eight people were there" << endl;
    cout << "and one of them is the culprit. You are the detective." << endl;
}

// Decides what to do depending on where we are in the game
void GameEngine::runStep() {
    if (state == STATE_MENU) {
        mainMenuStep();
    } else if (state == STATE_PLAYING) {
        gameStep();
    } else if (state == STATE_WON || state == STATE_LOST) {
        endGame();
    }
}

void GameEngine::mainMenuStep() {
    cout << "\n-------- Main Menu --------" << endl;
    cout << "[1] New Game" << endl;
    cout << "[2] View Leader/Score Board" << endl;
    cout << "[3] About" << endl;
    cout << "[4] Rules" << endl;
    cout << "[5] Exit" << endl;
    int choice = readNumber("Choice: ", 1, 5);

    switch (choice) {
    case MENU_NEW_GAME:
        startNewGame();
        break;
    case MENU_LEADERBOARD:
        if (scoreBoard == nullptr) {
            throw FileException("Score board is not connected.");
        }
        scoreBoard->display();
        break;
    case MENU_ABOUT:
        showFile("about.txt");
        break;
    case MENU_RULES:
        showRules();
        break;
    case MENU_EXIT:
        state = STATE_EXIT;
        cout << "Goodbye, detective!" << endl;
        break;
    }
}

void GameEngine::showRules() {
    loadRules();
    cout << "\n-------------- RULES --------------" << endl;
    cout << "Maximum turns        : " << maxTurns << endl;
    cout << "Starting credibility : " << startCredibility << endl;
    cout << "Every wrong step     : -" << wrongStepPenalty << " credibility" << endl;
    cout << "Every wrong word     : -" << wrongWordPenalty << " credibility" << endl;
    cout << "Win                  : Accuse the correct culprit" << endl;
    cout << "Lose                 : Credibility reaches zero or turns run out" << endl;
    cout << "Viewing the board is free (it does not use a turn)." << endl;
    cout << "Interview limits     : Victim 80, Partners 50, Owner's Child 75, PA 35," << endl;
    cout << "                       house help can be interviewed any time." << endl;
}

// Asks for the detective name. No spaces allowed, so we ask to use _ or .
string GameEngine::readDetectiveName() {
    cout << "Enter detective name (no spaces): ";
    string name = readLine();

    bool hasLetter = false;
    bool hasSpace = false;
    for (int i = 0; i < (int)name.length(); i++) {
        if ((name[i] >= 'A' && name[i] <= 'Z') ||
            (name[i] >= 'a' && name[i] <= 'z') ||
            (name[i] >= '0' && name[i] <= '9')) {
            hasLetterOrNumber = true;
        }

        if (name[i] == ' ') {
            hasSpace = true;
        } else {
            hasLetter = true;
        }
        if (name[i] == '|') {
            throw InvalidInputException("The | symbol is not allowed in a name.");
        }
    }
    if (!hasLetter) {
        throw InvalidInputException("Name cannot be empty.");
    }
    if (hasSpace) {
        cout << "Your name has spaces. Replace each space with:" << endl;
        cout << "[1] underscore ( _ )" << endl;
        cout << "[2] dot ( . )" << endl;
        int choice = readNumber("Pick: ", 1, 2);
        char replacement = (choice == 1) ? '_' : '.';
        for (int i = 0; i < (int)name.length(); i++) {
            if (name[i] == ' ') {
                name[i] = replacement;
            }
        }
    }
    return name;
}

void GameEngine::startNewGame() {
    cout << "\n============== NEW GAME ==============" << endl;
    string name = readDetectiveName();

    loadRules();
    culpritIndex = rand() % SUSPECT_COUNT;     // secretly pick one of the 7 suspects
    loadClueFile();
    loadCharacters();
    cottage.loadFromFile("locations.txt", culpritIndex);
    scrabble.loadWords(word1, word2);

    detective.startNewCase(name, startCredibility);
    mergedClue.clear();
    word1Solved = false;
    word2Solved = false;
    state = STATE_PLAYING;

    cout << "\nWelcome, Detective " << name << "! A culprit has been secretly chosen." << endl;
    cout << "You have " << maxTurns << " turns and " << startCredibility << " credibility. The game begins!" << endl;
}

void GameEngine::showStatus() {
    cout << "\n------------------------------------------------" << endl;
    cout << "Credibility: " << detective.getCredibility()
         << " | Turns used: " << detective.getTurns() << "/" << maxTurns << endl;
    detective.displayRacks();
}

void GameEngine::showGameMenu() {
    cout << "\n-------- Game Menu --------" << endl;
    cout << "[1] Visit a Location" << endl;
    cout << "[2] Interview a Person" << endl;
    cout << "[3] View Scrabble Board (free - no turn)" << endl;
    cout << "[4] Form a Word" << endl;
    cout << "[5] Accuse a Suspect" << endl;
    cout << "[6] Quit" << endl;
}

// One round of the game: show menu, do the chosen action, count the turn
void GameEngine::gameStep() {
    showStatus();
    showGameMenu();
    int choice = readNumber("Choice: ", 1, 6);

    bool turnUsed = false;
    switch (choice) {
    case 1:
        turnUsed = visitLocation();
        break;
    case 2:
        turnUsed = interviewPerson();
        break;
    case 3:
        cout << endl << scrabble;              // free action, no turn
        break;
    case 4:
        turnUsed = formWord();
        break;
    case 5:
        turnUsed = accuseSuspect();
        break;
    case 6:
        if (askYesNo("Really quit? This game will not be saved (Y/N): ")) {
            state = STATE_MENU;
            cout << "You left the investigation." << endl;
        }
        break;
    }

    if (turnUsed) {
        detective.addTurn();
        cout << "--- TURN " << detective.getTurns() << " used ---" << endl;
    }
    checkGameOver();
}

// ---------------------------------------------------------------------
//  Actions
// ---------------------------------------------------------------------

// Visit a location. Returns true if a turn was used.
bool GameEngine::visitLocation() {
    cottage.displayLocations();
    int index = readNumber("Pick: ", 1, cottage.getLocationCount()) - 1;
    string placeName = cottage.getLocationName(index);

    // already searched before -> ask if the player wants to see the letter again
    if (cottage.isSearched(index)) {
        if (!askYesNo("You have already searched the " + placeName + ". Search again? (Y/N): ")) {
            return false;                      // go back, no turn used
        }
        Clue again = cottage.searchLocation(index);
        cout << "Letter " << again.clueLetter << " is at position " << again.cluePosition
             << " of Word 1." << endl;
        return true;
    }

    if (!askYesNo("You have NOT searched the " + placeName + " yet. Search? (Y/N): ")) {
        return false;
    }
    Clue clue = cottage.searchLocation(index);
    scrabble.placeLetter(clue);                // may throw an exception
    detective.collectClue(clue);
    cout << "Letter " << clue.clueLetter << " collected at position " << clue.cluePosition
         << " of Word 1." << endl;
    cout << "Letter has been placed." << endl;
    return true;
}

// Interview a person. Returns true if a turn was used.
bool GameEngine::interviewPerson() {
    cout << "\n====== Character Menu ======" << endl;
    for (int i = 0; i < PEOPLE_COUNT; i++) {
        cout << "[" << i + 1 << "] " << people[i]->getName() << " (" << people[i]->getRole() << ") - ";
        if (people[i]->isInterviewed()) {
            cout << "Interviewed" << endl;
        } else {
            cout << "NOT Interviewed" << endl;
        }
    }
    cout << "============================" << endl;

    int index = readNumber("Pick: ", 1, PEOPLE_COUNT) - 1;
    Character* person = people[index];

    // already interviewed -> ask if the player wants to hear it again
    if (person->isInterviewed()) {
        if (!askYesNo(person->getName() + " has already been interviewed. Interview again? (Y/N): ")) {
            return false;
        }
        person->display();                     // polymorphism: each person talks differently
        Clue again = person->giveClue();
        cout << "Letter " << again.clueLetter << " is at position " << again.cluePosition
             << " of Word 2." << endl;
        return true;
    }

    // first interview: the detective needs enough credibility
    int needed = person->getRequiredCredibility();
    if (detective.getCredibility() < needed) {
        throw LowCredibilityException(person->getName(), needed);
    }

    if (!askYesNo("You have NOT interviewed " + person->getName() + " yet. Interview? (Y/N): ")) {
        return false;
    }
    cout << endl;
    person->display();
    Clue clue = person->giveClue();
    scrabble.placeLetter(clue);                // may throw an exception
    detective.collectClue(clue);
    person->markInterviewed();
    cout << "Letter " << clue.clueLetter << " collected at position " << clue.cluePosition
         << " of Word 2." << endl;
    cout << "Letter has been placed." << endl;
    return true;
}

// Form a word from a completed row. Returns true if a turn was used.
bool GameEngine::formWord() {
    int rowNumber = readNumber("Which word do you want to form? (1 or 2): ", 1, 2);
    WordRow row = (rowNumber == 1) ? WORD_1 : WORD_2;
    bool alreadySolved = (rowNumber == 1) ? word1Solved : word2Solved;

    if (alreadySolved) {
        cout << "You already solved that word." << endl;
        return false;
    }
    if (!scrabble.isRowComplete(row)) {
        throw WordNotCompleteException("Word " + intToString(rowNumber) +
                                       " is not complete yet. Collect all its letters first!");
    }

    cout << "Type the word: ";
    string guess = readLine();
    if (!scrabble.checkWord(row, guess)) {
        throw InvalidWordException("Wrong word! Look at the board again, detective.");
    }

    cout << "Correct! The word is " << toUpperCase(guess) << "." << endl;
    if (rowNumber == 1) {
        word1Solved = true;
    } else {
        word2Solved = true;
    }
    if (word1Solved && word2Solved) {
        revealCulprit();
    }
    return true;
}

// Both words are solved: show them together and point to the culprit's role
void GameEngine::revealCulprit() {
    Character* culprit = findCulprit();
    // operator+ merges the two racks with a space between them
    mergedClue = detective.getRack(WORD_1) + detective.getRack(WORD_2);
    cout << "\nBoth words solved:" << endl;
    cout << "  " << mergedClue.getLettersAsString() << endl;
    cout << "  " << word1 << " + " << word2 << " = " << culprit->getNationality()
         << " -> the " << culpritRole << " is the culprit!" << endl;
    cout << "Now use [5] Accuse a Suspect." << endl;
}

// Accuse a suspect. Returns true if a turn was used.
bool GameEngine::accuseSuspect() {
    if (!(word1Solved && word2Solved)) {
        throw InvalidMoveException("You cannot accuse anyone yet. Solve both words first!");
    }

    cout << "\n====== Suspects ======" << endl;
    for (int i = 1; i < PEOPLE_COUNT; i++) {      // index 0 is the victim, not a suspect
        cout << "[" << i << "] " << people[i]->getName() << " (" << people[i]->getRole() << ")" << endl;
    }
    cout << "======================" << endl;

    int pick = readNumber("Accuse who? ", 1, SUSPECT_COUNT);
    Character* accused = people[pick];
    cout << "Accuse: " << *accused << endl;

    if (accused->isCulprit) {                     // friend access
        cout << accused->getName() << " is the culprit!" << endl;
        state = STATE_WON;
    } else {
        throw WrongAccusationException(accused->getName());
    }
    return true;
}

// ---------------------------------------------------------------------
//  Game over handling
// ---------------------------------------------------------------------

// Called from main() when an exception was caught. Applies the penalty.
void GameEngine::handleException(const GameException& error) {
    if (state != STATE_PLAYING) {
        return;
    }
    int kind = error.getPenaltyKind();
    if (kind == GameException::NO_PENALTY) {
        return;                                    // simple typing mistake
    }

    int penalty = wrongStepPenalty;
    if (kind == GameException::WRONG_WORD) {
        penalty = wrongWordPenalty;
    }
    detective.loseCredibility(penalty);
    detective.addTurn();
    cout << "Credibility -" << penalty << ". A turn was used. (Credibility now: "
         << detective.getCredibility() << ")" << endl;
    checkGameOver();
}

// Checks the lose conditions
void GameEngine::checkGameOver() {
    if (state != STATE_PLAYING) {
        return;
    }
    if (detective.getCredibility() <= 0) {
        cout << "\nYour credibility reached zero. Nobody believes you anymore!" << endl;
        state = STATE_LOST;
    } else if (detective.getTurns() >= maxTurns) {
        cout << "\nYou ran out of turns!" << endl;
        state = STATE_LOST;
    }
}

// Shows WIN/LOSE, saves the score, clears the screen
void GameEngine::endGame() {
    bool won = (state == STATE_WON);
    state = STATE_MENU;                            // set first so we never repeat this step

    Character* culprit = findCulprit();
    string culpritName = (culprit != nullptr) ? culprit->getName() : "Unknown";

    cout << "\n======================================================" << endl;
    if (won) {
        cout << "  " << detective.getName() << " WIN!" << endl;
    } else {
        cout << "  " << detective.getName() << " LOSE!" << endl;
    }
    cout << "  Final credibility: " << detective.getCredibility()
         << " | Turns used: " << detective.getTurns()
         << " | Culprit: " << culpritRole << " " << culpritName << endl;
    cout << "======================================================" << endl;

    int turnsLeft = maxTurns - detective.getTurns();
    if (turnsLeft < 0) {
        turnsLeft = 0;
    }
    if (scoreBoard != nullptr) {
        scoreBoard->addScore(detective.getName(), won ? "WIN" : "LOSE",
                             detective.getCredibility(), turnsLeft, culpritRole);
    }
    waitForEnter();
    clearScreen();
}