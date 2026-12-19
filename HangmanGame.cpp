#include "HangmanGame.h"

#include <cctype>

HangmanGame::HangmanGame(const std::string& secretWord, int maxWrongGuesses)
    : wrongCount(0), maxWrong(maxWrongGuesses > 0 ? maxWrongGuesses : 6) {
    for (char c : secretWord) {
        secret += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
}

GuessResult HangmanGame::guess(char letter) {
    unsigned char uc = static_cast<unsigned char>(letter);
    if (!std::isalpha(uc)) {
        return GuessResult::Invalid;
    }
    char c = static_cast<char>(std::tolower(uc));

    if (guessed.count(c) > 0) {
        return GuessResult::AlreadyGuessed;
    }
    guessed.insert(c);

    if (secret.find(c) != std::string::npos) {
        return GuessResult::Correct;
    }
    ++wrongCount;
    return GuessResult::Wrong;
}

bool HangmanGame::isWon() const {
    for (char c : secret) {
        if (guessed.count(c) == 0) {
            return false;
        }
    }
    return true;
}

bool HangmanGame::isLost() const {
    return wrongCount >= maxWrong;
}

bool HangmanGame::isOver() const {
    return isWon() || isLost();
}

std::string HangmanGame::getMaskedWord() const {
    std::string result;
    for (std::size_t i = 0; i < secret.size(); ++i) {
        if (i > 0) {
            result += ' ';
        }
        result += guessed.count(secret[i]) ? secret[i] : '_';
    }
    return result;
}

std::string HangmanGame::getSecretWord() const {
    return secret;
}

std::string HangmanGame::getWrongLetters() const {
    std::string result;
    for (char c : guessed) {   // std::set keeps them in alphabetical order
        if (secret.find(c) == std::string::npos) {
            if (!result.empty()) {
                result += ' ';
            }
            result += c;
        }
    }
    return result;
}

int HangmanGame::getWrongCount() const {
    return wrongCount;
}

int HangmanGame::getMaxWrong() const {
    return maxWrong;
}

int HangmanGame::getRemainingGuesses() const {
    return maxWrong - wrongCount;
}
