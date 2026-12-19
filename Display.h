#ifndef DISPLAY_H
#define DISPLAY_H

#include <string>
#include "HangmanGame.h"

// Everything the player sees in the terminal.
namespace Display {
    void clearScreen();
    void showTitle();
    void drawGallows(int wrongCount);          // stages 0 to 6
    void showGameState(const HangmanGame& game);
    void showEndScreen(const HangmanGame& game);
}

#endif // DISPLAY_H