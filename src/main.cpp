#include <algorithm>
#include <array>
#include <iostream>
#include <set>
#include <string>
#include <vector>

#include "Trie.cpp"
#include "Array.cpp"

using namespace std;

template <typename Dictionary>
void runTrial(Dictionary& dictionary, const string& dictionaryName) {
    array<char, 5> correctLetters{};
    set<char> invalidLetters;
    set<char> requiredLetters;
    array<set<char>, 5> invalidAtPosLetters;

    vector<string> validWords;
    char userGuessLetters[5];

    cout << "\n==============================\n";
    cout << dictionaryName << " TRIAL\n";
    cout << "==============================\n";

    dictionary.loadWordsFromFile("../data/words.txt");

    cout << "\nAll words:\n";
    dictionary.printAllWords();

    bool searching = true;

    while (searching) {
        string userGuess;

        cout << "\n\nEnter in your guessed word: ";
        cin >> userGuess;

        while (userGuess.length() != 5) {
            cout << "Invalid String Length. "
                 << "Please enter a word with 5 letters: ";
            cin >> userGuess;
        }

        copy(userGuess.begin(), userGuess.end(), userGuessLetters);

        for (int i = 0; i < 5; i++) {
            string letterColor;

            while (true) {
                cout << "Was '" << userGuessLetters[i]
                     << "' green, yellow, or grey: ";

                cin >> letterColor;

                if (letterColor == "green") {
                    correctLetters[i] = userGuessLetters[i];
                    break;
                }
                else if (letterColor == "yellow") {
                    requiredLetters.insert(userGuessLetters[i]);
                    invalidAtPosLetters[i].insert(userGuessLetters[i]);
                    break;
                }
                else if (letterColor == "gray" ||
                         letterColor == "grey") {
                    invalidLetters.insert(userGuessLetters[i]);
                    break;
                }
                else {
                    cout << "Invalid color. "
                         << "Please enter green, yellow, or grey.\n";
                }
            }
        }

        dictionary.pruneTree(
            correctLetters,
            invalidLetters,
            invalidAtPosLetters,
            requiredLetters
        );

        validWords = dictionary.getValidWords();

        cout << "\nValid words:\n";
        dictionary.printValidWords();
        cout << "\n";

        if (validWords.size() == 1) {
            searching = false;
            cout << "One possible word remains.\n";
        }
        else if (validWords.empty()) {
            searching = false;
            cout << "Cannot find word in library! Sorry!\n";
        }
    }
}

int main() {
    Trie trie;
    WordArray wordArray;

    runTrial(trie, "TRIE");
    runTrial(wordArray, "ARRAY");

    return 0;
}