
#ifndef SUFFIXTREE_H
#define SUFFIXTREE_H

#include <string>
#include <vector>

using namespace std;

class SuffixNode {
public:
    int start;
    int end;
    int suffixStart;
    vector<SuffixNode*> children;

    SuffixNode(int s, int e, int suffix = -1);
};

class SuffixTree {
private:
    SuffixNode* root;
    string text;

    void insertSuffix(int suffixStart);
    void collectWords(SuffixNode* node, vector<string>& results);
    void clear(SuffixNode* node);
    bool findPrefixNode(string prefix, SuffixNode*& matchNode);

public:
    SuffixTree(string input);
    ~SuffixTree();

    bool search(string pattern);
    vector<string> autocomplete(string prefix);
};

#endif
