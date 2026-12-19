#include "Display.h"

#include <iostream>

namespace Display {

void clearScreen() {
    // ANSI escape code: clear screen and move the cursor to the top-left.
    std::cout << "\033[2J\033[H" << std::flush;
}

void showTitle() {
    std::cout << "=====================\n"
              << "       HANGMAN\n"
              << "=====================\n\n";
}

void drawGallows(int wrongCount) {
    if (wrongCount < 0) wrongCount = 0;
    if (wrongCount > 6) wrongCount = 6;

    const char* head     = wrongCount >= 1 ? "O" : " ";
    const char* leftArm  = wrongCount >= 3 ? "/" : " ";
    const char* body     = wrongCount >= 2 ? "|" : " ";
    const char* rightArm = wrongCount >= 4 ? "\\" : " ";
    const char* leftLeg  = wrongCount >= 5 ? "/" : " ";
    const char* rightLeg = wrongCount >= 6 ? "\\" : " ";

    std::cout << "  +---+\n"
              << "  |   |\n"
              << "  " << head << "   |\n"
              << " " << leftArm << body << rightArm << "  |\n"
              << " " << leftLeg << " " << rightLeg << "  |\n"
              << "      |\n"
              << "=========\n\n";
}

void showGameState(const HangmanGame& game) {
    clearScreen();
    showTitle();
    drawGallows(game.getWrongCount());

    std::string wrong = game.getWrongLetters();
    std::cout << "Word:          " << game.getMaskedWord() << "\n"
              << "Wrong letters: " << (wrong.empty() ? "-" : wrong) << "\n"
              << "Guesses left:  " << game.getRemainingGuesses() << "\n\n";
}

void showEndScreen(const HangmanGame& game) {
    showGameState(game);
    if (game.isWon()) {
        std::cout << "You win! The word was \"" << game.getSecretWord() << "\".\n";
    } else {
        std::cout << "You lose! The word was \"" << game.getSecretWord() << "\".\n";
    }
}

} // namespace Display
