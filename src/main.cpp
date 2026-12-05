#include <array>
#include <set>
#include <fstream>
#include <iostream>
#include "Trie.cpp"

using namespace std;

int main () {
    array<char, 5> correctLetters{};
    set<char> invalidLetters;
    array<set<char>, 5> invalidAtPosLetters;
    vector<string> validWords;
    char userGuessLetters[5];


    Trie trie;

    trie.loadWordsFromFile("../data/words.txt");

    trie.printAllWords();

    bool searching = true;
    while(searching) {
        //Ask user for word, store green/yellow/grey (I hope I did this right -Kenneth)
        string userGuess = "nothing";
        cout << "\nEnter in your guessed word: ";
        cin >> userGuess;
        while (userGuess.length() != 5) {
            cout << "Invalid String Length. Please enter a word with 5 letters: ";
            cin >> userGuess;
        }

        copy(userGuess.begin(), userGuess.end(), userGuessLetters);
        string letterColor = "grey";
        for (int i = 0; i < 5; i++) {
            cout << "Was '" << userGuessLetters[i] << "' green, yellow, or grey: ";
            cin >> letterColor;
            if (letterColor == "green") {
                correctLetters[i] = userGuessLetters[i];
            }
            else if (letterColor == "yellow") {
                invalidAtPosLetters[i].insert(userGuessLetters[i]);
            }
            else if (letterColor == "gray" || "grey") {
                invalidLetters.insert(userGuessLetters[i]);
            }
            else {
                cout << "Invalid String. Please enter a valid color: ";
                i--;
            }
        }
        cout << '\n';

        trie.pruneTree(correctLetters, invalidLetters, invalidAtPosLetters);
        validWords = trie.getValidWords();
        trie.printValidWords();
        if(validWords.size() == 1) {
            searching = false;
        }
        if(validWords.size() == 0){
            searching = false;
            cout << "Cannot find word in library! Sorry! \n";
        }
    }

}
