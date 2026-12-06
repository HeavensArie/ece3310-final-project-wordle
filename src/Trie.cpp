#include <array>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Trie {
private:
    struct TrieNode {
        unordered_map<char, TrieNode*> children;
        const char letter;
        const int level;
        bool isValid = true;

        TrieNode(char nodeLetter, int nodeLevel = 0)
            : letter(nodeLetter), level(nodeLevel) {}

        bool hasChild(char value) const {
            return children.find(value) != children.end();
        }

        TrieNode* getChildNode(char value) const {
            auto iterator = children.find(value);

            if (iterator == children.end()) {
                return nullptr;
            }

            return iterator->second;
        }
    };

    TrieNode root;

public:
    Trie() : root('\0', 0) {}

    void insertWord(const string& newWord) {
        if (newWord.length() != 5) {
            cout << "Invalid String Length. "
                 << "Please enter a word with 5 letters\n";
            return;
        }

        TrieNode* currentNode = &root;

        for (char value : newWord) {
            if (currentNode->hasChild(value)) {
                currentNode = currentNode->getChildNode(value);
            }
            else {
                TrieNode* newNode =
                    new TrieNode(value, currentNode->level + 1);

                currentNode->children.insert({value, newNode});
                currentNode = newNode;
            }
        }
    }

    void printAllWords() const {
        vector<string> allWords = getAllWords();

        for (const string& word : allWords) {
            cout << word << " ";
        }
    }

    vector<string> getAllWords() const {
        vector<string> allWords;
        string word;

        getAllWordsHelper(&root, word, allWords);

        return allWords;
    }

    void getAllWordsHelper(
        const TrieNode* currentNode,
        string& word,
        vector<string>& allWords) const {

        if (currentNode->level >= 5) {
            allWords.push_back(word);
            return;
        }

        for (const auto& entry : currentNode->children) {
            word.push_back(entry.first);

            getAllWordsHelper(
                entry.second,
                word,
                allWords
            );

            word.pop_back();
        }
    }

    void pruneTree(
        const array<char, 5>& correctLetters,
        const set<char>& invalidLetters,
        const array<set<char>, 5>& invalidAtPosLetters,
        const set<char>& requiredLetters) {

        pruneTreeHelper(
            &root,
            correctLetters,
            invalidLetters,
            invalidAtPosLetters
        );

        string word;

        removeWordsMissingRequiredLetters(
            &root,
            word,
            requiredLetters
        );
    }

    void pruneTreeHelper(
        TrieNode* currentNode,
        const array<char, 5>& correctLetters,
        const set<char>& invalidLetters,
        const array<set<char>, 5>& invalidAtPosLetters) {

        if (currentNode->level >= 5 ||
            !currentNode->isValid) {
            return;
        }

        bool foundValidChild = false;

        for (const auto& entry : currentNode->children) {
            char childChar = entry.first;
            TrieNode* childNode = entry.second;

            int position = childNode->level - 1;

            bool followsRules =
                (correctLetters[position] == '\0' ||
                 correctLetters[position] == childChar) &&
                invalidLetters.find(childChar) == invalidLetters.end() &&
                invalidAtPosLetters[position].find(childChar) ==
                    invalidAtPosLetters[position].end();

            childNode->isValid =
                childNode->isValid && followsRules;

            if (childNode->isValid) {
                pruneTreeHelper(
                    childNode,
                    correctLetters,
                    invalidLetters,
                    invalidAtPosLetters
                );

                foundValidChild = true;
            }
        }

        currentNode->isValid =
            currentNode->isValid && foundValidChild;
    }

    void removeWordsMissingRequiredLetters(
        TrieNode* currentNode,
        string& word,
        const set<char>& requiredLetters) {

        if (!currentNode->isValid) {
            return;
        }

        if (currentNode->level >= 5) {
            for (char requiredLetter : requiredLetters) {
                if (word.find(requiredLetter) == string::npos) {
                    currentNode->isValid = false;
                    return;
                }
            }

            return;
        }

        for (auto& entry : currentNode->children) {
            word.push_back(entry.first);

            removeWordsMissingRequiredLetters(
                entry.second,
                word,
                requiredLetters
            );

            word.pop_back();
        }
    }

    void printValidWords() const {
        vector<string> validWords = getValidWords();

        for (const string& word : validWords) {
            cout << word << " ";
        }
    }

    vector<string> getValidWords() const {
        vector<string> validWords;
        string word;

        getAllValidHelper(
            &root,
            word,
            validWords
        );

        return validWords;
    }

    void getAllValidHelper(
        const TrieNode* currentNode,
        string& word,
        vector<string>& validWords) const {

        if (!currentNode->isValid) {
            return;
        }

        if (currentNode->level >= 5) {
            validWords.push_back(word);
            return;
        }

        for (const auto& entry : currentNode->children) {
            if (entry.second->isValid) {
                word.push_back(entry.first);

                getAllValidHelper(
                    entry.second,
                    word,
                    validWords
                );

                word.pop_back();
            }
        }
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