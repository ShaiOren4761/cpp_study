#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <stack>
using namespace std;


// Convert prerequisites to an adj map - Dependancy: [course]
// Traverse DFS-like. Maintain for each path the visited values. 
// Every value popped from visit stack in moved to finalized.
// If a node is visited and it's value is already in visited - loop detected. Return false.



bool DFS(unordered_map<int,vector<int>>& adj_list, unordered_set<int>&finalized, unordered_set<int>& seen, int visit){
    if (!adj_list.count(visit)) {
        finalized.insert(visit);
        return true; // Dead end
    }

    if (seen.count(visit)) return false; // We're revisitng the same value. Loop!
    
    if (finalized.count(visit)) return true; // We've reached a finalized node. 

    seen.insert(visit);
    
    for (int adj: adj_list[visit]) {
        if (!DFS(adj_list, finalized, seen, adj)) return false;
    }

    seen.erase(visit);
    finalized.insert(visit);

    return true;
}

bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
    unordered_map<int,vector<int>> adj_list;

    for (auto prereq: prerequisites){
        adj_list[prereq[1]].push_back(prereq[0]);
    }

    unordered_set<int> seen;
    unordered_set<int> finalized;
    bool dfs;

    for (auto& node: adj_list){
        dfs = DFS(adj_list, finalized, seen, node.first);
        if (!dfs) return false;
    }


    return true;
}




void Test(const string& name, int numCourses,
          vector<vector<int>> prerequisites, bool expected) {

    bool actual = canFinish(numCourses, prerequisites);

    cout << (actual == expected ? "PASS" : "FAIL")
         << " | " << name
         << " | Expected: " << boolalpha << expected
         << " | Actual: " << actual << "\n";
}

int main() {
    // Basic cases
    Test("Single course", 1, {}, true);
    Test("Single dependency", 2, {{1, 0}}, true);
    Test("Simple cycle", 2, {{1, 0}, {0, 1}}, false);
    Test("Self dependency", 1, {{0, 0}}, false);

    // Linear dependencies
    Test("Linear chain", 5, {
        {1, 0}, {2, 1}, {3, 2}, {4, 3}
    }, true);

    Test("Three-node cycle", 4, {
        {3, 1}, {2, 3}, {1, 2}
    }, false);

    // Multiple prerequisites / branching
    Test("Multiple prerequisites", 5, {
        {2, 0}, {2, 1}, {3, 2}, {4, 3}
    }, true);

    Test("Diamond graph", 4, {
        {1, 0}, {2, 0}, {3, 1}, {3, 2}
    }, true);

    // Cycle hidden in one of multiple branches
    Test("Branching with hidden cycle", 3, {
        {1, 0}, {0, 1}, {2, 0}
    }, false);

    // Disconnected components
    Test("Independent groups", 7, {
        {1, 0}, {2, 0}, {3, 1},
        {4, 2}, {6, 5}
    }, true);

    Test("Disconnected cycle", 7, {
        {1, 0}, {2, 1},
        {4, 3}, {5, 4}, {3, 5}
    }, false);

    // Larger cycles
    Test("Long cycle", 6, {
        {1, 0}, {2, 1}, {3, 2},
        {4, 3}, {2, 4}, {5, 0}
    }, false);

    Test("Many paths, no cycle", 6, {
        {1, 0}, {2, 0},
        {3, 1}, {3, 2},
        {4, 1}, {4, 3},
        {5, 2}, {5, 4}
    }, true);

    // No dependencies at all
    Test("No dependencies", 10, {}, true);

    return 0;
}
