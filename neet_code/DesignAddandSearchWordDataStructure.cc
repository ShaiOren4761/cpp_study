#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;

class WordDictionary {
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

    WordDictionary() {
        root = new Node{false, {}};
    }

    ~WordDictionary() {
        delete(root);
    }
    
    void addWord(string word) {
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

        for (int i=0; i < word.length(); i++){
            char c = word[i];

            if (n->ptrs.count(c)){
                n = n->ptrs[c];
            }
            else if (c == '.'){
                if (i+1 == word.length()) return true;

                bool result;
                for (auto next: n->ptrs){
                    result += recursiveSearch(&word[i+1], next.second);
                }

                return result;
            }
            else{
                return false;
            }
        }

        return n->flag;
    }

    private:
    Node* root;

    bool recursiveSearch(string word, Node* n) {

        for (int i=0; i < word.length(); i++){
            char c = word[i];

            if (n->ptrs.count(c)){
                n = n->ptrs[c];
            }
            else if (c == '.'){
                if (i+1 == word.length()) return true;

                bool result;
                for (auto next: n->ptrs){
                    result += recursiveSearch(&word[i+1], next.second);
                }

                return result;
            }
            else{
                return false;
            }
        }

        return n->flag;
    }
};


int main() {
    int passed = 0;
    int total = 0;

    auto Test = [&](WordDictionary& dict, string word, bool expected) {
        total++;
        bool actual = dict.search(word);

        if (actual == expected) passed++;

        cout << (actual == expected ? "PASS" : "FAIL")
             << " | Test #" << total
             << " | Search: \"" << word << "\""
             << " | Expected: " << boolalpha << expected
             << " | Actual: " << actual << '\n';
    };

    // 1. Empty dictionary
    {
        WordDictionary d;

        Test(d, "a", false);
        Test(d, "abc", false);
        Test(d, ".", false);
        Test(d, "..", false);
        Test(d, ".a", false);
        Test(d, "a.", false);
    }

    // 2. Official example
    {
        WordDictionary d;

        d.addWord("day");
        d.addWord("bay");
        d.addWord("may");

        Test(d, "say", false);
        Test(d, "day", true);
        Test(d, ".ay", true);
        Test(d, "b..", true);
    }

    // 3. Single-character words
    {
        WordDictionary d;

        d.addWord("a");

        Test(d, "a", true);
        Test(d, "b", false);
        Test(d, ".", true);
        Test(d, "..", false);
        Test(d, "a.", false);
        Test(d, ".a", false);
        Test(d, "aa", false);
    }

    // 4. Single word
    {
        WordDictionary d;

        d.addWord("abcd");

        Test(d, "abcd", true);
        Test(d, "abc", false);
        Test(d, "abcde", false);

        Test(d, ".bcd", true);
        Test(d, "a.cd", true);
        Test(d, "ab.d", true);
        Test(d, "abc.", true);

        Test(d, "..cd", true);
        Test(d, ".b.d", true);
        Test(d, ".bc.", true);
        Test(d, "a..d", true);
        Test(d, "a.c.", true);
        Test(d, "ab..", true);

        Test(d, "ab.", false);
        Test(d, "a.", false);
        Test(d, ".", false);
        Test(d, "..", false);
        Test(d, ".bc", false);
        Test(d, "a..", false);
        Test(d, "abcd.", false);
        Test(d, "abc..", false);
    }

    // 5. Multiple branches
    {
        WordDictionary d;

        d.addWord("bad");
        d.addWord("dad");
        d.addWord("mad");
        d.addWord("map");
        d.addWord("cat");
        d.addWord("car");

        Test(d, ".ad", true);
        Test(d, ".at", true);
        Test(d, ".ar", true);
        Test(d, ".ap", true);
        Test(d, ".az", false);

        Test(d, "b.d", true);
        Test(d, "b.p", false);
        Test(d, "m.p", true);
        Test(d, "c.r", true);

        Test(d, "..d", true);
        Test(d, "..p", true);
        Test(d, "..z", false);
        Test(d, ".a.", true);
        Test(d, ".z.", false);

        Test(d, "ca.", true);
        Test(d, "ma.", true);
        Test(d, "da.", true);
        Test(d, "zz.", false);
    }

    // 6. Shared prefixes
    {
        WordDictionary d;

        d.addWord("apple");
        d.addWord("apply");
        d.addWord("application");

        Test(d, "app", false);
        Test(d, "appl", false);
        Test(d, "apple", true);
        Test(d, "apply", true);

        Test(d, "ap.", false);
        Test(d, "app.", false);
        Test(d, "appl.", true);
        Test(d, "app..", true);
        Test(d, "a..le", true);
        Test(d, ".pp.y", true);

        Test(d, "applicatio.", true);
        Test(d, "applicati..", true);
        Test(d, "applicatioz", false);
        Test(d, "application.", false);

        d.addWord("app");

        Test(d, "app", true);
        Test(d, "ap.", true);
        Test(d, ".p.", true);
        Test(d, "apple", true);
    }

    // 7. Words that are prefixes of other words
    {
        WordDictionary d;

        d.addWord("a");
        d.addWord("ab");
        d.addWord("abc");
        d.addWord("abcd");
        d.addWord("abcde");

        Test(d, ".", true);
        Test(d, "..", true);
        Test(d, "a.", true);
        Test(d, "ab.", true);
        Test(d, "abc.", true);
        Test(d, "abcd.", true);
        Test(d, "abcde.", false);

        Test(d, ".b", true);
        Test(d, ".bc", true);
        Test(d, ".b.d", true);
        Test(d, "a.c.e", true);
        Test(d, "a.c.f", false);
    }

    // 8. Repeated characters
    {
        WordDictionary d;

        d.addWord("aaaa");
        d.addWord("aaaab");
        d.addWord("aaaba");

        Test(d, "aaaa", true);
        Test(d, "aaa.", true);
        Test(d, "aa..", true);
        Test(d, "..aa", true);
        Test(d, "a.a.", true);

        Test(d, "aaa", false);
        Test(d, "aa.", false);
        Test(d, "a..", false);
        Test(d, "aaaaa", false);
        Test(d, "aaaa.", true);
        Test(d, "aaa.b", true);
        Test(d, "aaa.c", false);
    }

    // 9. Duplicate insertions
    {
        WordDictionary d;

        d.addWord("hello");
        d.addWord("hello");
        d.addWord("hello");

        Test(d, "hello", true);
        Test(d, "hell", false);
        Test(d, "hell.", true);
        Test(d, "hel..", true);
        Test(d, ".ell.", true);
        Test(d, "hello.", false);
    }

    // 10. Different branches and lengths
    {
        WordDictionary d;

        d.addWord("axxx");
        d.addWord("byyy");
        d.addWord("czzz");
        d.addWord("dog");
        d.addWord("door");
        d.addWord("doom");

        Test(d, ".xxx", true);
        Test(d, ".yyy", true);
        Test(d, ".zzz", true);
        Test(d, ".xyz", false);

        Test(d, "..xx", true);
        Test(d, "..yy", true);
        Test(d, "..zz", true);
        Test(d, "..xy", false);

        Test(d, "do.", true);
        Test(d, "do..", true);
        Test(d, "doo.", true);
        Test(d, "dog.", false);
        Test(d, ".og", true);
        Test(d, ".oo.", true);
        Test(d, ".oo", false);
    }

    // 11. Maximum-length words
    {
        WordDictionary d;

        string word(25, 'a');
        string prefix(24, 'a');

        d.addWord(word);

        Test(d, word, true);
        Test(d, prefix, false);
        Test(d, prefix + ".", true);
        Test(d, "." + prefix, true);
        Test(d, ".." + string(23, 'a'), true);
        Test(d, string(23, 'a') + "..", true);
        Test(d, string(23, 'a') + ".b", false);
        Test(d, string(23, 'a') + ".", false);
        Test(d, prefix + "b", false);

        d.addWord(prefix + "b");

        Test(d, prefix + "b", true);
        Test(d, word, true);
    }

    // 12. All 26 letters
    {
        WordDictionary d;

        for (char c = 'a'; c <= 'z'; c++) {
            d.addWord(string(1, c));
        }

        Test(d, ".", true);
        Test(d, "..", false);
        Test(d, "a", true);
        Test(d, "z", true);
        Test(d, "z.", false);
        Test(d, ".z", false);
    }

    // 13. Stress test: 676 distinct words
    {
        WordDictionary d;

        for (char a = 'a'; a <= 'z'; a++) {
            for (char b = 'a'; b <= 'z'; b++) {
                string word;
                word += a;
                word += b;
                word += "xyz";
                d.addWord(word);
            }
        }

        Test(d, "..xyz", true);
        Test(d, "..xyy", false);
        Test(d, "..xy", false);
        Test(d, "..x", false);
        Test(d, "..", false);

        Test(d, "a.xyz", true);
        Test(d, ".zxyz", true);
        Test(d, "zzx..", true);
        Test(d, "aax.z", true);
        Test(d, "abxy.", true);

        Test(d, "abxyz.", false);
        Test(d, "abx.", false);
        Test(d, "zzxyq", false);
    }

    // Final summary
    cout << "\n================================\n";
    cout << "PASSED: " << passed << " / " << total << '\n';
    cout << "FAILED: " << total - passed << '\n';
    cout << "================================\n";

    return passed == total ? 0 : 1;
}