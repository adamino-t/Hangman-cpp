#ifndef HANGMANGAME_H
#define HANGMANGAME_H

#include <string>
#include <set>

// What happened after a guess.
enum class GuessResult {
    Correct,        // letter is in the word
    Wrong,          // letter is not in the word
    AlreadyGuessed, // letter was guessed before
    Invalid         // not a letter (a digit, a symbol, ...)
};

// The rules and state of one round of Hangman. No input/output happens here.
class HangmanGame {
public:
    explicit HangmanGame(const std::string& secretWord, int maxWrongGuesses = 6);

    GuessResult guess(char letter);

    bool isWon() const;
    bool isLost() const;
    bool isOver() const;

    std::string getMaskedWord() const;     // e.g. "_ a _ _ m a _"
    std::string getSecretWord() const;
    std::string getWrongLetters() const;   // e.g. "q x z"
    int getWrongCount() const;
    int getMaxWrong() const;
    int getRemainingGuesses() const;

private:
    std::string secret;
    std::set<char> guessed;   // every letter guessed so far
    int wrongCount;
    int maxWrong;
};

#endif // HANGMANGAME_H