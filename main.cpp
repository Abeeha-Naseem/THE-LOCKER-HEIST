// =====================================================================
//  main.cpp  -  THE LOCKER HEIST (driver file)
//  main() only starts the game engine and catches every game exception.
// =====================================================================
#include "heist.h"
#include <cstdlib>
#include <ctime>

int main() {
    srand((unsigned int)time(0));              // so the culprit is different every game

    // The score board is created here and only "used" by the engine (association)
    ScoreBoard board("leader/scoreBoard.txt");

    GameEngine& engine = GameEngine::getInstance();   // the one and only engine
    engine.setScoreBoard(&board);

    engine.showWelcome();

    // Keep running the game one step at a time until the player exits.
    // Every exception thrown anywhere in the game is caught right here.
    while (engine.getState() != STATE_EXIT) {
        try {
            engine.runStep();
        } catch (const GameException& error) {
            cout << "\n[!] " << error.getMessage() << endl;
            engine.handleException(error);     // takes credibility if it was a wrong step
        }
    }

    GameEngine::destroyInstance();             // free the engine and all its memory
    return 0;
}
