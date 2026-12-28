// Would've been nice to have solved this before my Google interview 
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
using namespace std;

bool RulesValidity(unordered_map<char,vector<char>>& adj_list, unordered_set<char>&finalized, unordered_set<char>& seen, char visit, string& result){
    if (!adj_list.count(visit)) {
        finalized.insert(visit);
        return true; // Dead end
    }

    if (seen.count(visit)) return false; // We're revisitng the same value. Loop!
    
    if (finalized.count(visit)) return true; // We've reached a finalized node. 

    seen.insert(visit);
    
    for (char adj: adj_list[visit]) {
        if (!RulesValidity(adj_list, finalized, seen, adj, result)) return false;
    }

    seen.erase(visit);
    finalized.insert(visit);
    result.push_back(visit);

    return true;
}

string foreignDictionary(vector<string>& words) {
    // Phase 1 : Construct rule graph

    unordered_map<char,vector<char>> rules;
    string s1;
    string s2;
    bool ruleFound;

    for (int i=0; i < words.size()-1; i++){

        s1 = words[i];
        s2 = words[i+1];
        ruleFound = false;

        for (int c = 0; c < s1.length() && c < s2.length(); c++){

            if (s1[c] != s2[c]){ // Letter difference == lexical rule
                rules[s1[c]].push_back(s2[c]); // s1[c] preceeds s2[c] lexicographically
                ruleFound = true;
                break; // No more comparisons relevant 
            }
        }
        if (!ruleFound && s1.length() > s2.length()) return ""; // prefix detected

    }

    // Phase 2 : Check rule graph validity + construct possible result
    string result = "";
    unordered_set<char> seen;
    unordered_set<char> finalized;
    bool validity;

    for (auto& node: rules){ // Map via DFS the graph, no cycles may exist in a valid ruleset.
        validity = RulesValidity(rules, finalized, seen, node.first, result);
        if (!validity) return "";
    }

    // Phase 3 : Return rule graph letters + letters with no rules
    reverse(result.begin(), result.end());

    for (string word: words){
        for (char letter: word){
            if (result.find(letter) == string::npos) result.push_back(letter);
        }
    }

    return result;
}


// Returns an empty string if the result is valid.
// Otherwise, returns a description of the problem.
string validateResult(const vector<string>& words, const string& result) {

    unordered_set<char> required;

    for (const string& word : words) {
        for (char c : word) {
            required.insert(c);
        }
    }

    // Every distinct character must appear exactly once.
    if (result.size() != required.size()) {
        return "Wrong number of characters";
    }

    unordered_map<char, int> position;

    for (int i = 0; i < (int)result.size(); i++) {
        char c = result[i];

        if (!required.count(c)) {
            return "Output contains an unknown character";
        }

        if (position.count(c)) {
            return "Output contains duplicate characters";
        }

        position[c] = i;
    }

    // Verify that all consecutive words are lexicographically ordered
    // according to the alphabet returned by the implementation.
    for (int i = 0; i + 1 < (int)words.size(); i++) {

        const string& a = words[i];
        const string& b = words[i + 1];

        int j = 0;

        while (j < (int)a.size() &&
               j < (int)b.size() &&
               a[j] == b[j]) {
            j++;
        }

        // No differing character: check prefix validity.
        if (j == (int)min(a.size(), b.size())) {
            if (a.size() > b.size()) {
                return "Invalid prefix ordering";
            }
            continue;
        }

        // First differing character determines word ordering.
        if (position[a[j]] >= position[b[j]]) {
            return "Alphabet violates word ordering";
        }
    }

    return "";
}

void Test(const string& name,
          vector<string> words,
          bool expectedValid) {

    string result = foreignDictionary(words);

    bool passed;
    string reason;

    if (!expectedValid) {
        passed = result.empty();
        if (!passed) {
            reason = "Expected empty string (invalid dictionary)";
        }
    }
    else {
        if (result.empty()) {
            passed = false;
            reason = "Expected a valid alphabet, got empty string";
        }
        else {
            reason = validateResult(words, result);
            passed = reason.empty();
        }
    }

    cout << (passed ? "PASS" : "FAIL")
         << " | " << name
         << " | Result: \"" << result << "\"";

    if (!passed) {
        cout << " | " << reason;
    }

    cout << '\n';
}

int main() {

    int total = 0;

    auto run = [&](const string& name,
                   vector<string> words,
                   bool valid) {
        Test(name, words, valid);
        total++;
    };

    // =========================
    // Official / classic cases
    // =========================

    run("Classic example",
        {"wrt", "wrf", "er", "ett", "rftt"}, true);

    run("Two characters",
        {"z", "x"}, true);

    run("Basic cycle",
        {"z", "x", "z"}, false);

    run("Invalid prefix",
        {"abc", "ab"}, false);


    // =========================
    // Basic cases
    // =========================

    run("Single word",
        {"abc"}, true);

    run("Single character",
        {"a"}, true);

    run("Two identical words",
        {"abc", "abc"}, true);

    run("Three identical words",
        {"xyz", "xyz", "xyz"}, true);

    run("Simple chain",
        {"a", "b", "c", "d"}, true);

    run("Reverse alphabetical order",
        {"z", "y", "x"}, true);

    run("Different last character",
        {"abc", "abd"}, true);

    run("Different first character",
        {"abc", "bcd"}, true);

    run("Different middle character",
        {"abc", "adc"}, true);


    // =========================
    // Prefix cases
    // =========================

    run("Valid prefix",
        {"ab", "abc"}, true);

    run("Increasing prefixes",
        {"a", "ab", "abc", "abcd"}, true);

    run("Longer word before prefix",
        {"hello", "hell"}, false);

    run("Invalid prefix after valid pair",
        {"abc", "abd", "ab"}, false);

    run("Identical words then invalid prefix",
        {"abc", "abc", "ab"}, false);

    run("Different character before shorter word ends",
        {"abcd", "ac"}, true);

    run("Prefix then invalid prefix",
        {"a", "ab", "a"}, false);


    // =========================
    // Graph structure
    // =========================

    run("Two independent constraints",
        {"baa", "bac", "caa"}, true);

    run("Branching dependencies",
        {"za", "zb", "ca", "cb"}, true);

    run("Multiple connected rules",
        {"cab", "cad", "dab", "dac"}, true);

    run("Repeated constraints",
        {"ab", "ac", "zb", "zc"}, true);

    run("Constraints discovered in different positions",
        {"abc", "abd", "bbc", "bbd", "cbc", "cbd"}, true);

    run("Disconnected characters",
        {"abc", "abd"}, true);

    run("No constraints at all",
        {"abcdef"}, true);

    run("Repeated character in word",
        {"aaa", "aab", "abb", "bbb"}, true);

    run("Valid ordering despite unusual alphabet",
        {"ab", "ac", "aa"}, true);


    // =========================
    // Cycles
    // =========================

    run("Two-node cycle",
        {"a", "b", "a"}, false);

    run("Three-node cycle",
        {"a", "b", "c", "a"}, false);

    run("Cycle discovered at second character",
        {"ab", "aa", "ab"}, false);

    run("Cycle with unrelated characters",
        {"ab", "ac", "aa", "ab"}, false);

    run("Cycle with repeated prefixes",
        {"ba", "ab", "bb"}, false);


    // =========================
    // Longer inputs
    // =========================

    vector<string> alphabet;

    for (char c = 'a'; c <= 'z'; c++) {
        alphabet.push_back(string(1, c));
    }

    run("Full alphabet chain", alphabet, true);


    vector<string> reversedAlphabet;

    for (char c = 'z'; c >= 'a'; c--) {
        reversedAlphabet.push_back(string(1, c));
    }

    run("Full reversed alphabet", reversedAlphabet, true);


    vector<string> repeatedWords(500, "abcdefghijklmnopqrstuvwxyz");

    run("500 identical words", repeatedWords, true);


    string longPrefix(200, 'a');

    run("Long common prefix",
        {longPrefix + "b", longPrefix + "c"}, true);


    // =========================
    // Final
    // =========================

    cout << "\nFinished " << total << " tests.\n";

    return 0;
}