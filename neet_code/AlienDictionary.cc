/*


once we have the rule graph ready, we check it for loops via DFS - meaning check the topology of the graph, if no topology is possible (cycle detected) we return empty output.

Otherwise, if we have topology, we return it + all other letters not in the rules (I'll find a way to track them)
*/

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;


string foreignDictionary(vector<string>& words) {
    // Phase 1 : Construct rule graph

    /*
    compare letter by letter every pair of words in sorted order

    every equal pair of letters is boring
    different pair - add an edge in the rule graph. ai < bi == [key: a : adj_list.push_back(bi)]
    if the first word is shorter than second, just move on.
    otherwise, we track if a difference was found. if no difference was found, we have a prefix.
    once we find 1 rule we continue to the next pair.
    */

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

    for (auto p: rules){
        cout << p.first +": |";
        for (auto c: p.second){
            cout << c << " |";
        }
    }


    // Phase 2 : Check rule graph validity


    // Phase 3 : Return rule graph letters + letters with no rules

    return "";
}


int main(){

    vector<string> input = {"c", "d"};
    foreignDictionary(input);
    return 0;
}