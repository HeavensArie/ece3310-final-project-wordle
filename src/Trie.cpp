#include <fstream>
#include <iostream>
#include <array>
#include <string>
#include <unordered_map>
#include <vector>
#include <set>

using namespace std;

class Trie {
    private:
        struct TrieNode {
            unordered_map<char, TrieNode*> children;
            const char letter;
            const int level;
            bool isValid = true;

            TrieNode(char nodeLetter, int nodeLevel = 0) : letter(nodeLetter), level (nodeLevel) {}

            bool hasChild(char letter) {
                //auto itr = children.find(letter);
                return children.find(letter) != children.end();
            }

            TrieNode* getChildNode(char letter){
                auto itr = children.find(letter);
                if(itr == children.end()) {
                    return nullptr;
                }
                return  itr->second;
            }

        };
        TrieNode root;

    public:
        Trie(): root('\0', 0){}

        //Adds word into the trie
        void insertWord(const string& newWord){
            if(newWord.size() == 5) {
                TrieNode* currNode = &root;
                for(char letter : newWord) {
                    if(currNode->hasChild(letter)){
                        currNode = currNode->getChildNode(letter);
                    } else { // Letter doesn't exist as a child
                        TrieNode* newLetterNode = new TrieNode(letter, currNode->level + 1);
                        currNode->children.insert({letter, newLetterNode});
                        currNode = newLetterNode;
                    }
                }
            } else {
                cout << "Invalid String Length. Please enter a word with 5 letters";
            }

        }

        //Prints all words in trie
        void printAllWords() const{
            vector<string> allWords = getAllWords();
            for(string word: allWords) {
                cout << word << " ";
            }
        }

        //Returns all words in a vector
        vector<string> getAllWords() const{
            vector<string> allWords;
            string word = "";
            const TrieNode* currNode = &root;
            getAllWordsHelper(currNode, word, allWords);
            return allWords;
        }

        //Uses recursion to build words based on trie nodes
        void getAllWordsHelper(const TrieNode* currNode, string& word, vector<string>& allWords) const{
            if(currNode->level >= 5) {
                allWords.push_back(word);
                return;
            } else {
                for(const auto& line : currNode->children) {
                    char currChar = line.first;
                    TrieNode* currNode = line.second;
                    word.push_back(currChar);
                    getAllWordsHelper(currNode, word, allWords);
                    word.pop_back();
                }
            }
        }

        //Sets nodes as invalid based on passed in rules. 
        void pruneTree(const array<char, 5>& correctLetters, const set<char>& invalidLetters, const array<set<char>,5>& invalidAtPosLetters) {
            TrieNode* currNode = &root;
            pruneTreeHelper(currNode, correctLetters, invalidLetters, invalidAtPosLetters);
        }

        //Sets node as valid if it follows all rules and also has a valid letter that uses it
        void pruneTreeHelper(TrieNode* currNode, const array<char, 5>& correctLetters, const set<char>& invalidLetters, const array<set<char>,5>& invalidAtPosLetters){
            if(currNode->level >= 5) {
                return;
            } else {
                bool foundValidChild =false;
                for(const auto& line : currNode->children) {
                    char childChar = line.first;
                    TrieNode* childNode = line.second;
                    int position = (childNode -> level)-1;

                    bool childFollowsRules = (correctLetters[position] == '\0' || correctLetters[position] == childChar) &&
                                    invalidLetters.find(childChar) == invalidLetters.end() &&
                                    invalidAtPosLetters[position].find(childChar) == invalidAtPosLetters[position].end();

                    childNode->isValid = childNode->isValid && childFollowsRules && currNode->isValid;

                    if(childNode->isValid) {
                        pruneTreeHelper(childNode, correctLetters, invalidLetters, invalidAtPosLetters); 
                        foundValidChild = true;
                    }
                }
                currNode->isValid = foundValidChild && currNode->isValid;
            }
        }

        void printValidWords() const{
            vector<string> validWords = getValidWords();
            for(string word: validWords) {
                cout << word << " ";
            }
        }

        vector<string> getValidWords() const{
            vector<string> validWords;
            string word = "";
            const TrieNode* currNode = &root;
            getAllValidHelper(currNode, word, validWords);
            return validWords;
        }

        void getAllValidHelper(const TrieNode* currNode, string& word, vector<string>& validWords) const{
            if(!currNode->isValid) {
                return;
            }
            if(currNode->level >= 5) {
                validWords.push_back(word);
                return;
            } else {
                for(const auto& line : currNode->children) {
                    char childChar = line.first;
                    TrieNode* childNode = line.second;
                    if(childNode->isValid){
                        word.push_back(childChar);
                        getAllValidHelper(childNode, word, validWords);
                        word.pop_back();
                    }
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
                } else {
                    cout << "Skipping invalid word: " << word << "\n";
                }
            }
            inputFile.close(); 
            cout << wordCount << " words loaded.\n";
        }
};