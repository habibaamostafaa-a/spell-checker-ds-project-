
#include "SpellChecker.h"

#include <algorithm>
#include <cctype>
#include <utility>

// ==========================================
// LOWERCASE
// ==========================================

string SpellChecker::lowerCase(string value) {
    transform(
        value.begin(),
        value.end(),
        value.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        }
    );

    return value;
}

// ==========================================
// EDIT DISTANCE
// ==========================================

int editDistance(string a, string b) {
    int m = (int)a.length();
    int n = (int)b.length();

    vector<vector<int>> dp(
        m + 1, vector<int>(n + 1)
    );

    for (int i = 0; i <= m; i++)
        dp[i][0] = i;

    for (int j = 0; j <= n; j++)
        dp[0][j] = j;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            }
            else {
                dp[i][j] = 1 + min({
                    dp[i - 1][j],
                    dp[i][j - 1],
                    dp[i - 1][j - 1]
                    });
            }
        }
    }

    return dp[m][n];
}

// ==========================================
// LOAD DICTIONARY INTO SPELL CHECKER
// ==========================================

void SpellChecker::setDictionary(vector<string> loadedWords) {
    words.clear();

    string dictionaryText;

    for (string word : loadedWords) {
        word = lowerCase(word);
        words.push_back(word);
        dictionaryText += word + "#";
    }

    if (words.empty()) {
        tree.reset();
        return;
    }

    tree = make_unique<SuffixTree>(dictionaryText);
}

// ==========================================
// CHECK DICTIONARY STATUS
// ==========================================

bool SpellChecker::hasDictionary() const {
    return tree != nullptr;
}

int SpellChecker::getWordCount() const {
    return (int)words.size();
}

// ==========================================
// SPELL CHECK
// ==========================================

string SpellChecker::checkSpelling(string word) {
    if (!hasDictionary())
        return "Please load the dictionary first.";

    word = lowerCase(word);

    if (word.empty())
        return "Please enter a word.";

    for (const string& w : words) {
        if (word == w)
            return "Correct spelling!";
    }

    string result =
        "Incorrect spelling!\r\n\r\nSuggestions:\r\n";

    bool found = false;

    for (const string& w : words) {
        if (editDistance(word, w) <= 2) {
            result += "- " + w + "\r\n";
            found = true;
        }
    }

    if (!found)
        result += "No suggestions found.";

    return result;
}

// ==========================================
// AUTOCORRECT
// ==========================================

string SpellChecker::autocorrect(string word) {
    if (!hasDictionary())
        return "Please load the dictionary first.";

    word = lowerCase(word);

    if (word.empty())
        return "Please enter a word.";

    int bestDistance = 3;
    string bestWord = "";

    for (const string& w : words) {
        int distance = editDistance(word, w);

        if (distance < bestDistance) {
            bestDistance = distance;
            bestWord = w;
        }
    }

    if (bestWord.empty()) {
        return "No autocorrect suggestion found.";
    }

    return "Original word: " + word +
        "\r\nSuggested correction: " + bestWord;
}

// ==========================================
// AUTOCOMPLETE
// ==========================================

string SpellChecker::autocomplete(string prefix) {
    if (!hasDictionary())
        return "Please load the dictionary first.";

    prefix = lowerCase(prefix);

    if (prefix.empty())
        return "Please enter the beginning of a word.";

    vector<string> suggestions = tree->autocomplete(prefix);

    string result = "Autocomplete suggestions:\r\n\r\n";

    if (suggestions.empty()) {
        result += "No suggestions found.";
    }
    else {
        for (const string& w : suggestions)
            result += "- " + w + "\r\n";
    }

    return result;
}

// ==========================================
// SUBSTRING SEARCH
// ==========================================

string SpellChecker::searchWord(string value) {
    if (!hasDictionary())
        return "Please load the dictionary first.";

    value = lowerCase(value);

    if (value.empty())
        return "Please enter text to search.";

    if (tree->search(value))
        return "Substring found!";

    return "Substring not found!";
}
