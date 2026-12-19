#include "WordBank.h"

#include <cctype>
#include <fstream>

WordBank::WordBank()
    : words{
          "apple",    "banana",   "computer", "keyboard", "program",
          "hangman",  "elephant", "giraffe",  "mountain", "village",
          "library",  "pyramid",  "journey",  "lantern",  "whisper",
          "puzzle",   "rhythm",   "oxygen",   "galaxy",   "volcano",
          "penguin",  "dolphin",  "chocolate","umbrella", "treasure"
      },
      rng(std::random_device{}()) {}

bool WordBank::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        return false;
    }

    std::vector<std::string> loaded;
    std::string line;
    while (std::getline(file, line)) {
        // Trim surrounding whitespace (including a Windows '\r').
        std::size_t start = line.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) {
            continue;
        }
        std::size_t end = line.find_last_not_of(" \t\r\n");
        std::string word = line.substr(start, end - start + 1);

        if (isAllLetters(word)) {
            loaded.push_back(toLower(word));
        }
    }

    if (loaded.empty()) {
        return false;
    }
    words = std::move(loaded);
    return true;
}

std::string WordBank::getRandomWord() {
    if (words.empty()) {
        return "hangman";
    }
    std::uniform_int_distribution<std::size_t> dist(0, words.size() - 1);
    return words[dist(rng)];
}

std::size_t WordBank::size() const {
    return words.size();
}

std::string WordBank::toLower(const std::string& s) {
    std::string result;
    for (char c : s) {
        result += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return result;
}

bool WordBank::isAllLetters(const std::string& s) {
    if (s.empty()) {
        return false;
    }
    for (char c : s) {
        if (!std::isalpha(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}
