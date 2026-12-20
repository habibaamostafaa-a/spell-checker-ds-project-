
#include "SuffixTree.h"

#include <algorithm>

// ==========================================
// SUFFIX NODE CONSTRUCTOR
// ==========================================

SuffixNode::SuffixNode(int s, int e, int suffix) {
    start = s;
    end = e;
    suffixStart = suffix;
}

// ==========================================
// INSERT SUFFIX
// ==========================================

void SuffixTree::insertSuffix(int suffixStart) {
    SuffixNode* current = root;
    int i = suffixStart;

    while (i < (int)text.length()) {
        bool found = false;

        for (SuffixNode* child : current->children) {
            if (text[child->start] == text[i]) {
                found = true;
                int j = child->start;

                while (j <= child->end &&
                    i < (int)text.length() &&
                    text[j] == text[i]) {
                    j++;
                    i++;
                }

                if (j > child->end) {
                    current = child;
                }
                else {
                    SuffixNode* split =
                        new SuffixNode(child->start, j - 1);

                    current->children.erase(
                        remove(
                            current->children.begin(),
                            current->children.end(),
                            child
                        ),
                        current->children.end()
                    );

                    current->children.push_back(split);
                    child->start = j;
                    split->children.push_back(child);

                    SuffixNode* newLeaf =
                        new SuffixNode(
                            i,
                            (int)text.length() - 1,
                            suffixStart
                        );

                    split->children.push_back(newLeaf);
                    return;
                }

                break;
            }
        }

        if (!found) {
            SuffixNode* newLeaf =
                new SuffixNode(
                    i,
                    (int)text.length() - 1,
                    suffixStart
                );

            current->children.push_back(newLeaf);
            return;
        }
    }
}

// ==========================================
// COLLECT WORDS
// ==========================================

void SuffixTree::collectWords(
    SuffixNode* node,
    vector<string>& results
) {
    if (node->children.empty()) {
        int start = node->suffixStart;

        if (start >= 0 &&
            (start == 0 || text[start - 1] == '#')) {

            size_t finish = text.find('#', start);

            if (finish == string::npos)
                finish = text.find('$', start);

            if (finish != string::npos && finish > start) {
                results.push_back(
                    text.substr(start, finish - start)
                );
            }
        }

        return;
    }

    for (SuffixNode* child : node->children)
        collectWords(child, results);
}

// ==========================================
// CLEAR TREE
// ==========================================

void SuffixTree::clear(SuffixNode* node) {
    for (SuffixNode* child : node->children)
        clear(child);

    delete node;
}

// ==========================================
// FIND PREFIX NODE
// ==========================================

bool SuffixTree::findPrefixNode(
    string prefix,
    SuffixNode*& matchNode
) {
    SuffixNode* current = root;
    int i = 0;

    if (prefix.empty()) {
        matchNode = root;
        return true;
    }

    while (i < (int)prefix.length()) {
        bool found = false;

        for (SuffixNode* child : current->children) {
            if (text[child->start] == prefix[i]) {
                found = true;
                int j = child->start;

                while (j <= child->end &&
                    i < (int)prefix.length()) {

                    if (text[j] != prefix[i])
                        return false;

                    j++;
                    i++;
                }

                if (i == (int)prefix.length()) {
                    matchNode = child;
                    return true;
                }

                if (j > child->end)
                    current = child;
                else
                    return false;

                break;
            }
        }

        if (!found)
            return false;
    }

    return false;
}

// ==========================================
// SUFFIX TREE CONSTRUCTOR
// ==========================================

SuffixTree::SuffixTree(string input) {
    text = input + "$";
    root = new SuffixNode(-1, -1);

    for (int i = 0; i < (int)text.length(); i++)
        insertSuffix(i);
}

// ==========================================
// SUFFIX TREE DESTRUCTOR
// ==========================================

SuffixTree::~SuffixTree() {
    clear(root);
}

// ==========================================
// SUBSTRING SEARCH
// ==========================================

bool SuffixTree::search(string pattern) {
    SuffixNode* current = root;
    int i = 0;

    while (i < (int)pattern.length()) {
        bool found = false;

        for (SuffixNode* child : current->children) {
            if (text[child->start] == pattern[i]) {
                found = true;
                int j = child->start;

                while (j <= child->end &&
                    i < (int)pattern.length()) {

                    if (text[j] != pattern[i])
                        return false;

                    j++;
                    i++;
                }

                if (i == (int)pattern.length())
                    return true;

                if (j > child->end)
                    current = child;
                else
                    return false;

                break;
            }
        }

        if (!found)
            return false;
    }

    return true;
}

// ==========================================
// AUTOCOMPLETE
// ==========================================

vector<string> SuffixTree::autocomplete(string prefix) {
    vector<string> results;
    SuffixNode* matchNode = nullptr;

    if (findPrefixNode(prefix, matchNode))
        collectWords(matchNode, results);

    sort(results.begin(), results.end());

    results.erase(
        unique(results.begin(), results.end()),
        results.end()
    );

    return results;
}
