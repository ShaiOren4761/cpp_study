#include <string>

using namespace std;

class Solution {
public:
    string longestPalindrome(string s) {
        if (s.length() == 0) return "";

        pair<int,int> indices = {0,0};

        for (int i=0; i<s.length(); i++){
            pair<int,int> temp = palindromeLength(s,i);
            if (indices.second - indices.first < temp.second - temp.first){
                indices = temp;
            }
        }

        string result = "";
        for (int i = indices.first; i<=indices.second; i++){
            result += s[i];
        }

        return result;
    }

    pair<int,int> palindromeLength(const string& s, int start){
        // try start index for an even and odd length string
        int lenOdd = 1;
        int lenEven = 0;

        // odd scan
        int oleft = start-1;
        int oright = start+1;

        while (oleft >= 0 && oright < s.length()){
            if (s[oleft] != s[oright]) break;

            lenOdd++;
            oleft--;
            oright++;
        }

        // even scan
        int eleft = start;
        int eright = start+1;

        while (eleft >= 0 && eright < s.length()){
            if (s[eleft] != s[eright]) break;

            lenEven++;
            eleft--;
            eright++;
        }

        pair<int,int> indices = {0,0};
        if (lenOdd > lenEven) indices = {oleft, oright};
        else indices = {eleft, eright};

        return indices;
    }
};

int main(){
    return 0;
}