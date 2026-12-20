
#ifndef SPELLCHECKER_H
#define SPELLCHECKER_H

#include <string>
#include <vector>
#include <memory>
#include "SuffixTree.h"

using namespace std;

class SpellChecker {
private:
    vector<string> words;
    unique_ptr<SuffixTree> tree;

    string lowerCase(string value);

public:
    void setDictionary(vector<string> loadedWords);

    bool hasDictionary() const;
    int getWordCount() const;

    string checkSpelling(string word);
    string autocorrect(string word);
    string autocomplete(string prefix);
    string searchWord(string value);
};

#endif
