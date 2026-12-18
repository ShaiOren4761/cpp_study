#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class PrefixTree {
public:
    struct Node{
        bool flag;
        unordered_map<char,Node*> ptrs;

        ~Node(){
            for (auto kv: ptrs){
                delete(kv.second);
            }
        }
    };


    PrefixTree() {
        root = new Node{false, {}};
    }

    ~PrefixTree(){
        delete(root);
    }
    
    void insert(string word) {
        Node* n = root;

        for (char c : word){
            if (n->ptrs.count(c)){
                n = n->ptrs[c];
            }
            else{
                n->ptrs[c] = new Node{false, {}};
                n = n->ptrs[c];
            }
        }

        n->flag = true;
    }
    
    bool search(string word) {
        Node* n = root;

        for (char c : word){
            if (n->ptrs.count(c)){
                n = n->ptrs[c];
            }
            else{
                return false;
            }
        }

        return n->flag;
    }
    
    bool startsWith(string prefix) {
        Node* n = root;

        for (char c : prefix){
            if (n->ptrs.count(c)){
                n = n->ptrs[c];
            }
            else{
                return false;
            }
        }

        return true;
    }

    private:
        Node* root;
};

// root is an empty node
// every root has a set<char, Node> of pointers
// for each inserted word, create the path in the tree - add each letter in order starting from the root - mark TRUE at the final letter
// search requires going the path of the entire target word, TRUE must be at the final letter
// startsWith requires going the path of the target prefix, if the nodes exists return true regardless of flag

int main() {
    int passed = 0;
    int total = 0;

    auto Test = [&](string name, bool actual, bool expected) {
        total++;

        if (actual == expected) {
            passed++;
            cout << "PASS | " << name << "\n";
        } else {
            cout << "FAIL | " << name
                 << " | Expected: " << expected
                 << " | Actual: " << actual << "\n";
        }
    };

    // ==========================================
    // 1. Empty Trie
    // ==========================================
    {
        PrefixTree trie;

        Test("Empty: search a", trie.search("a"), false);
        Test("Empty: search abc", trie.search("abc"), false);
        Test("Empty: startsWith a", trie.startsWith("a"), false);
        Test("Empty: startsWith abc", trie.startsWith("abc"), false);
    }

    // ==========================================
    // 2. Official example
    // ==========================================
    {
        PrefixTree trie;

        trie.insert("dog");

        Test("Official: search dog", trie.search("dog"), true);
        Test("Official: search do", trie.search("do"), false);
        Test("Official: startsWith do", trie.startsWith("do"), true);

        trie.insert("do");

        Test("Official: search do after insertion", trie.search("do"), true);
        Test("Official: dog remains valid", trie.search("dog"), true);
    }

    // ==========================================
    // 3. Basic insertion
    // ==========================================
    {
        PrefixTree trie;

        trie.insert("abc");

        Test("Basic: abc exists", trie.search("abc"), true);
        Test("Basic: ab is not a word", trie.search("ab"), false);
        Test("Basic: a is not a word", trie.search("a"), false);

        Test("Basic: prefix a", trie.startsWith("a"), true);
        Test("Basic: prefix ab", trie.startsWith("ab"), true);
        Test("Basic: prefix abc", trie.startsWith("abc"), true);

        Test("Basic: prefix abcd", trie.startsWith("abcd"), false);
        Test("Basic: search abcd", trie.search("abcd"), false);
        Test("Basic: search xyz", trie.search("xyz"), false);
    }

    // ==========================================
    // 4. Insert shorter word after longer
    // ==========================================
    {
        PrefixTree trie;

        trie.insert("abcd");
        trie.insert("ab");

        Test("Shorter: ab exists", trie.search("ab"), true);
        Test("Shorter: abcd exists", trie.search("abcd"), true);
        Test("Shorter: abc is not a word", trie.search("abc"), false);
        Test("Shorter: abc is a prefix", trie.startsWith("abc"), true);
    }

    // ==========================================
    // 5. Insert longer word after shorter
    // ==========================================
    {
        PrefixTree trie;

        trie.insert("ab");
        trie.insert("abcd");

        Test("Longer: ab remains valid", trie.search("ab"), true);
        Test("Longer: abcd exists", trie.search("abcd"), true);
        Test("Longer: abc is not a word", trie.search("abc"), false);
        Test("Longer: abc is a prefix", trie.startsWith("abc"), true);
    }

    // ==========================================
    // 6. Multiple branches
    // ==========================================
    {
        PrefixTree trie;

        trie.insert("apple");
        trie.insert("apply");
        trie.insert("application");
        trie.insert("banana");
        trie.insert("band");
        trie.insert("bandana");

        Test("Branches: apple", trie.search("apple"), true);
        Test("Branches: apply", trie.search("apply"), true);
        Test("Branches: application", trie.search("application"), true);
        Test("Branches: banana", trie.search("banana"), true);
        Test("Branches: band", trie.search("band"), true);
        Test("Branches: bandana", trie.search("bandana"), true);

        Test("Branches: appl is not a word", trie.search("appl"), false);
        Test("Branches: ban is not a word", trie.search("ban"), false);

        Test("Branches: appl prefix", trie.startsWith("appl"), true);
        Test("Branches: ban prefix", trie.startsWith("ban"), true);

        Test("Branches: appz missing", trie.startsWith("appz"), false);
        Test("Branches: bad missing", trie.startsWith("bad"), false);
    }

    // ==========================================
    // 7. Duplicate insertions
    // ==========================================
    {
        PrefixTree trie;

        trie.insert("hello");
        trie.insert("hello");
        trie.insert("hello");

        Test("Duplicate: hello", trie.search("hello"), true);
        Test("Duplicate: hell is not a word", trie.search("hell"), false);
        Test("Duplicate: hell prefix", trie.startsWith("hell"), true);

        trie.insert("hell");

        Test("Duplicate: hell now exists", trie.search("hell"), true);
        Test("Duplicate: hello still exists", trie.search("hello"), true);
    }

    // ==========================================
    // 8. Single-character words
    // ==========================================
    {
        PrefixTree trie;

        trie.insert("a");
        trie.insert("b");
        trie.insert("z");

        Test("Single: a", trie.search("a"), true);
        Test("Single: b", trie.search("b"), true);
        Test("Single: z", trie.search("z"), true);

        Test("Single: c missing", trie.search("c"), false);
        Test("Single: aa missing", trie.search("aa"), false);
        Test("Single: startsWith az", trie.startsWith("az"), false);

        trie.insert("abc");

        Test("Single: a remains valid", trie.search("a"), true);
        Test("Single: abc exists", trie.search("abc"), true);
        Test("Single: ab is only prefix", trie.search("ab"), false);
    }

    // ==========================================
    // 9. Repeated characters
    // ==========================================
    {
        PrefixTree trie;

        trie.insert("aaaa");
        trie.insert("aaaab");
        trie.insert("aaaba");

        Test("Repeated: aaaa", trie.search("aaaa"), true);
        Test("Repeated: aaaab", trie.search("aaaab"), true);
        Test("Repeated: aaaba", trie.search("aaaba"), true);

        Test("Repeated: aaa not inserted", trie.search("aaa"), false);
        Test("Repeated: aaa prefix", trie.startsWith("aaa"), true);
        Test("Repeated: aaaaa missing", trie.search("aaaaa"), false);
    }

    // ==========================================
    // 10. Different words, shared prefix
    // ==========================================
    {
        PrefixTree trie;

        trie.insert("car");
        trie.insert("cat");
        trie.insert("can");
        trie.insert("cap");

        Test("Shared: car", trie.search("car"), true);
        Test("Shared: cat", trie.search("cat"), true);
        Test("Shared: can", trie.search("can"), true);
        Test("Shared: cap", trie.search("cap"), true);

        Test("Shared: ca not a word", trie.search("ca"), false);
        Test("Shared: ca prefix", trie.startsWith("ca"), true);
        Test("Shared: cab missing", trie.search("cab"), false);
    }

    // ==========================================
    // 11. Maximum-length word (1000 chars)
    // ==========================================
    {
        PrefixTree trie;

        string longWord(1000, 'a');
        string prefix999(999, 'a');
        string different = prefix999 + "b";

        trie.insert(longWord);

        Test("Long: 1000-char word exists",
             trie.search(longWord), true);

        Test("Long: 999-char prefix isn't a word",
             trie.search(prefix999), false);

        Test("Long: 999-char prefix exists",
             trie.startsWith(prefix999), true);

        Test("Long: different last character missing",
             trie.search(different), false);

        trie.insert(different);

        Test("Long: second word inserted",
             trie.search(different), true);

        Test("Long: original word preserved",
             trie.search(longWord), true);
    }

    // ==========================================
    // 12. All lowercase letters
    // ==========================================
    {
        PrefixTree trie;

        for (char c = 'a'; c <= 'z'; c++) {
            trie.insert(string(1, c));
        }

        bool allFound = true;

        for (char c = 'a'; c <= 'z'; c++) {
            if (!trie.search(string(1, c))) {
                allFound = false;
            }
        }

        Test("Alphabet: all 26 letters", allFound, true);
    }

    // ==========================================
    // 13. Many insertions
    // ==========================================
    {
        PrefixTree trie;

        vector<string> words;

        for (char a = 'a'; a <= 'z'; a++) {
            for (char b = 'a'; b <= 'z'; b++) {
                string word;
                word += a;
                word += b;
                words.push_back(word);
                trie.insert(word);
            }
        }

        bool allFound = true;

        for (const string& word : words) {
            if (!trie.search(word)) {
                allFound = false;
            }
        }

        Test("Stress: 676 two-letter words", allFound, true);
        Test("Stress: single a not inserted", trie.search("a"), false);
        Test("Stress: prefix a exists", trie.startsWith("a"), true);
    }

    // ==========================================
    // Final summary
    // ==========================================
    cout << "\n==================================\n";
    cout << "RESULT: " << passed << " / " << total << " passed\n";
    cout << "==================================\n";

    return 0;
}