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

    Trie trie;

    trie.loadWordsFromFile("../data/words.txt");

    trie.insertWord("hello");
    trie.insertWord("heros");
    trie.insertWord("messy");
    trie.printAllWords();
    correctLetters[0] = 'h';
    invalidLetters.insert('r');
    invalidAtPosLetters[3].insert('o');
    cout << '\n';
    trie.pruneTree(correctLetters, invalidLetters, invalidAtPosLetters);
    trie.printValidWords();
}
