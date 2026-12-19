#include <iostream>
#include <string>

#include "Display.h"
#include "HangmanGame.h"
#include "WordBank.h"

int main(int argc, char* argv[]) {
    WordBank bank;
    if (argc > 1) {
        if (!bank.loadFromFile(argv[1])) {
            std::cerr << "Could not load words from \"" << argv[1]
                      << "\". Using the built-in list instead.\n";
            std::cout << "Press Enter to continue...";
            std::string dummy;
            std::getline(std::cin, dummy);
        }
    }

    bool playAgain = true;
    while (playAgain) {
        HangmanGame game(bank.getRandomWord());
        std::string message;

        while (!game.isOver()) {
            Display::showGameState(game);
            if (!message.empty()) {
                std::cout << message << "\n";
            }
            std::cout << "Guess a letter: ";

            std::string input;
            if (!std::getline(std::cin, input)) {
                std::cout << "\nGoodbye!\n";
                return 0;
            }

            // Ignore surrounding spaces.
            std::size_t start = input.find_first_not_of(" \t\r");
            std::size_t end = input.find_last_not_of(" \t\r");
            if (start == std::string::npos) {
                message = "Please type a letter.";
                continue;
            }
            input = input.substr(start, end - start + 1);
            if (input.size() != 1) {
                message = "Please type just one letter.";
                continue;
            }

            char letter = input[0];
            switch (game.guess(letter)) {
                case GuessResult::Correct:
                    message = std::string("Yes! '") + letter + "' is in the word.";
                    break;
                case GuessResult::Wrong:
                    message = std::string("Sorry, '") + letter + "' is not in the word.";
                    break;
                case GuessResult::AlreadyGuessed:
                    message = std::string("You already guessed '") + letter + "'.";
                    break;
                case GuessResult::Invalid:
                    message = "That's not a letter. Try again.";
                    break;
            }
        }

        Display::showEndScreen(game);

        std::cout << "\nPlay again? (y/n): ";
        std::string answer;
        if (!std::getline(std::cin, answer) || answer.empty() ||
            (answer[0] != 'y' && answer[0] != 'Y')) {
            playAgain = false;
        }
    }

    std::cout << "Thanks for playing!\n";
    return 0;
}
