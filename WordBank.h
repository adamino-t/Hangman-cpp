#ifndef WORDBANK_H
#define WORDBANK_H

#include <string>
#include <vector>
#include <random>

// Holds the list of possible secret words and picks one at random.
class WordBank {
public:
    // Starts with a built-in list of words.
    WordBank();

    // Replaces the built-in list with words from a text file (one word per line).
    // Returns false if the file can't be opened or has no usable words.
    bool loadFromFile(const std::string& filename);

    // Returns a random word in lowercase.
    std::string getRandomWord();

    std::size_t size() const;

private:
    std::vector<std::string> words;
    std::mt19937 rng;   // random number generator

    static std::string toLower(const std::string& s);
    static bool isAllLetters(const std::string& s);
};

#endif // WORDBANK_H