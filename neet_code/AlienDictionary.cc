#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
using namespace std;

bool RulesValidity(unordered_map<char,vector<char>>& adj_list, unordered_set<char>&finalized, unordered_set<char>& seen, int visit){
    if (!adj_list.count(visit)) {
        finalized.insert(visit);
        return true; // Dead end
    }

    if (seen.count(visit)) return false; // We're revisitng the same value. Loop!
    
    if (finalized.count(visit)) return true; // We've reached a finalized node. 

    seen.insert(visit);
    
    for (int adj: adj_list[visit]) {
        if (!RulesValidity(adj_list, finalized, seen, adj)) return false;
    }

    seen.erase(visit);
    finalized.insert(visit);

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

    // Phase 2 : Check rule graph validity
    unordered_set<char> seen;
    unordered_set<char> finalized;
    bool validity;

    for (auto& node: rules){ // Map via DFS the graph, no cycles may exist in a valid ruleset.
        validity = RulesValidity(rules, finalized, seen, node.first);
        if (!validity) return "";
    }

    // Phase 3 : Return rule graph letters + letters with no rules


    return "a";
}


int main(){

    vector<string> input = {"hrn","hrf","er","enn","rfnn"};
    cout << foreignDictionary(input);
    return 0;
}