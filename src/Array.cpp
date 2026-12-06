#include <array>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

class WordArray {
private:
    struct WordEntry {
        string word;
        bool isValid = true;
    };

    vector<WordEntry> words;

public:
    void insertWord(const string& newWord) {
        if (newWord.length() != 5) {
            cout << "Invalid String Length. "
                 << "Please enter a word with 5 letters\n";
            return;
        }

        words.push_back({newWord, true});
    }

    void printAllWords() const {
        for (const WordEntry& entry : words) {
            cout << entry.word << " ";
        }
    }

    vector<string> getAllWords() const {
        vector<string> allWords;

        for (const WordEntry& entry : words) {
            allWords.push_back(entry.word);
        }

        return allWords;
    }

    void pruneTree(
        const array<char, 5>& correctLetters,
        const set<char>& invalidLetters,
        const array<set<char>, 5>& invalidAtPosLetters,
        const set<char>& requiredLetters) {

        for (WordEntry& entry : words) {
            if (!entry.isValid) {
                continue;
            }

            // Every yellow letter must appear somewhere in the word
            for (char requiredLetter : requiredLetters) {
                if (entry.word.find(requiredLetter) == string::npos) {
                    entry.isValid = false;
                    break;
                }
            }

            if (!entry.isValid) {
                continue;
            }

            // Check each position
            for (int position = 0; position < 5; position++) {
                char letter = entry.word[position];

                bool followsRules =
                    (correctLetters[position] == '\0' ||
                     correctLetters[position] == letter) &&
                    invalidLetters.find(letter) == invalidLetters.end() &&
                    invalidAtPosLetters[position].find(letter) ==
                        invalidAtPosLetters[position].end();

                if (!followsRules) {
                    entry.isValid = false;
                    break;
                }
            }
        }
    }

    void printValidWords() const {
        for (const string& word : getValidWords()) {
            cout << word << " ";
        }
    }

    vector<string> getValidWords() const {
        vector<string> validWords;

        for (const WordEntry& entry : words) {
            if (entry.isValid) {
                validWords.push_back(entry.word);
            }
        }

        return validWords;
    }

    void loadWordsFromFile(const string& fileName) {
        ifstream inputFile(fileName);

        if (!inputFile.is_open()) {
            cout << "Could not open file.\n";
            return;
        }

        string word;
        int wordCount = 0;

        while (inputFile >> word) {
            if (word.length() == 5) {
                insertWord(word);
                wordCount++;
            }
            else {
                cout << "Skipping invalid word: "
                     << word << "\n";
            }
        }

        inputFile.close();

        cout << wordCount << " words loaded.\n";
    }
};