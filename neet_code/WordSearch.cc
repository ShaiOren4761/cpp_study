#include <iostream>
#include <vector>

using namespace std;



bool recurse(vector<vector<char>>& board, const string& word, int i, int j, int c){
    if (c+1 == word.size() && board[i][j] == word[c]) return true;

    if (board[i][j] != word[c]) return false;

    board[i][j] = ' ';
    bool found = false;

    if (!found && i + 1 < board.size() && board[i+1][j] != ' '){ // up
       found = found || recurse(board, word, i+1, j, c+1);
    } 
    if (!found && i > 0 && board[i-1][j] != ' '){ // down
        found = found || recurse(board, word, i-1, j, c+1);
    } 
    if (!found && j > 0 && board[i][j-1] != ' '){ // left
        found = found || recurse(board, word, i, j-1, c+1);
    } 
    if (!found && j + 1 < board[i].size() && board[i][j+1] != ' '){ // right
        found = found || recurse(board, word, i, j+1, c+1);
    } 

    board[i][j] = word[c];

    return found;
}


bool exist(vector<vector<char>>& board, string word) {
    for (int i=0; i<board.size(); i++){
        for (int j=0; j<board[i].size(); j++){
            if (recurse(board, word, i, j, 0)) return true;
        }
    }

    return false;
}

int main() {
    vector<pair<vector<vector<char>>, string>> tests = {
        {{{'C','A','T'}}, "CAT"},
        {{{'T','A','C'}}, "CAT"},
        {{{'C'},{'A'},{'T'}}, "CAT"},
        {{{'C','X'},{'A','T'},{'X','S'}}, "CATS"},
        {{{'A','B'}}, "ABA"},
        {{{'A','X'},{'X','B'}}, "AB"},
        {{{'A'}}, "A"},
        {{{'A'}}, "B"},
        {{{'A','A'},{'A','A'}}, "AAAA"},
        {{{'A','A'},{'A','A'}}, "AAAAA"},
        {{{'A','B','X'},{'B','C','D'}}, "ABCD"},
        {{{'A','B','C','E'},
          {'S','F','C','S'},
          {'A','D','E','E'}}, "ABCCED"},
        {{{'A','B','C','E'},
          {'S','F','C','S'},
          {'A','D','E','E'}}, "ABCB"}
    };

    vector<bool> expected = {
        true, true, true, true, false,
        false, true, false, true, false,
        true, true, false
    };

    cout << boolalpha;

    for (int i = 0; i < tests.size(); i++) {
        auto& [board, word] = tests[i];

        bool result = exist(board, word);

        cout << "Test " << i + 1
             << " | Word: " << word
             << " | Result: " << result
             << " | Expected: " << expected[i]
             << " | " << (result == expected[i] ? "PASS" : "FAIL")
             << "\n";
    }

    return 0;
}