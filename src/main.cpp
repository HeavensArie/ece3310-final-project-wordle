#include <algorithm>
#include <array>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <set>
#include <string>
#include <vector>

#include "Trie.cpp"
#include "Array.cpp"

using namespace std;
using namespace chrono;

struct TrialTimes {
    double loadTime = 0.0;
    double pruneTime = 0.0;
    double validWordsTime = 0.0;
};

template <typename Dictionary>
TrialTimes runTrial(Dictionary& dictionary, const string& dictionaryName) {
    TrialTimes times;

    array<char, 5> correctLetters{};
    set<char> invalidLetters;
    set<char> requiredLetters;
    array<set<char>, 5> invalidAtPosLetters;

    char userGuessLetters[5];

    cout << "\n==============================\n";
    cout << dictionaryName << " TRIAL\n";
    cout << "==============================\n";

    auto loadStart = high_resolution_clock::now();

    dictionary.loadWordsFromFile("../data/words.txt");

    auto loadEnd = high_resolution_clock::now();

    times.loadTime =
        duration<double, milli>(loadEnd - loadStart).count();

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

        auto pruneStart = high_resolution_clock::now();

        dictionary.pruneTree(
            correctLetters,
            invalidLetters,
            invalidAtPosLetters,
            requiredLetters
        );

        auto pruneEnd = high_resolution_clock::now();

        auto validWordsStart = high_resolution_clock::now();

        vector<string> validWords =
            dictionary.getValidWords();

        auto validWordsEnd = high_resolution_clock::now();

        times.pruneTime +=
            duration<double, milli>(pruneEnd - pruneStart).count();

        times.validWordsTime +=
            duration<double, milli>(
                validWordsEnd - validWordsStart
            ).count();

        cout << "\nValid words:\n";

        for (const string& word : validWords) {
            cout << word << " ";
        }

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

    return times;
}

void printTimingResults(
    const string& name,
    const TrialTimes& times) {

    cout << "\n" << name << " TIMING RESULTS\n";
    cout << "------------------------------\n";
    cout << fixed << setprecision(6);

    cout << "Load and insertion time: "
         << times.loadTime << " ms\n";

    cout << "Total pruning time: "
         << times.pruneTime << " ms\n";

    cout << "Total get-valid-words time: "
         << times.validWordsTime << " ms\n";

    cout << "Total measured time: "
         << times.loadTime +
                times.pruneTime +
                times.validWordsTime
         << " ms\n";
}

int main() {
    Trie trie;
    WordArray wordArray;

    TrialTimes trieTimes =
        runTrial(trie, "TRIE");

    TrialTimes arrayTimes =
        runTrial(wordArray, "ARRAY");

    printTimingResults("TRIE", trieTimes);
    printTimingResults("ARRAY", arrayTimes);

    return 0;
}