#include <iostream>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <queue>

using namespace std;


bool validTree(int n, vector<vector<int>>& edges) {
    if (edges.empty() && n == 1) return true;
    // undirected trees have E = V - 1 edges. Check for that first.
    if (edges.size() != n-1) return false;

    // Convert edge list to adj list
    unordered_map<int,vector<int>> adj_list;

    for (auto edge: edges){
        adj_list[edge[0]].push_back(edge[1]);
        adj_list[edge[1]].push_back(edge[0]);
    }
    
    // Traverse via BFS - tracking nodes in-progress and finalized nodes
    // Trying to visit an in-progress node means a cycle exists, return false.
    queue<int>to_visit;
    unordered_set<int>in_progress;
    unordered_set<int>visited;

    to_visit.push(edges[0][0]); // Start vertex - first vertex in first edge
    in_progress.insert(edges[0][0]); 

    while(!to_visit.empty()){

        int current = to_visit.front();

        for (int adj : adj_list[current]){
            if (visited.count(adj)) continue; // Don't visit a finalized vertex.
            if (in_progress.count(adj)) return false; // We're trying to visit a vertex in progress, cycle!

            in_progress.insert(adj);
            to_visit.push(adj);
        }
        
        in_progress.erase(current);
        to_visit.pop();
        visited.insert(current);
    }

    return visited.size() == n;
};


void Test(const string& name, int n,
          vector<vector<int>> edges, bool expected) {

    bool actual = validTree(n, edges);

    cout << (actual == expected ? "PASS" : "FAIL")
         << " | " << name
         << " | Expected: " << boolalpha << expected
         << " | Actual: " << actual << "\n";
}

int main() {
    // Basic edge cases
    Test("Single node", 1, {}, true);
    Test("Two nodes connected", 2, {{0, 1}}, true);
    Test("Two nodes disconnected", 2, {}, false);
    Test("Three nodes chain", 3, {{0, 1}, {1, 2}}, true);
    Test("Three nodes cycle", 3, {{0, 1}, {1, 2}, {2, 0}}, false);

    // Official NeetCode examples
    Test("Official example 1", 5, {
        {0, 1}, {0, 2}, {0, 3}, {1, 4}
    }, true);

    Test("Official example 2", 5, {
        {0, 1}, {1, 2}, {2, 3}, {1, 3}, {1, 4}
    }, false);

    // Different valid tree structures
    Test("Linear chain", 6, {
        {0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}
    }, true);

    Test("Star graph", 6, {
        {0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}
    }, true);

    Test("Balanced branching tree", 7, {
        {0, 1}, {0, 2}, {1, 3},
        {1, 4}, {2, 5}, {2, 6}
    }, true);

    // Disconnected graphs
    Test("No edges", 5, {}, false);

    Test("Two independent trees", 6, {
        {0, 1}, {1, 2},
        {3, 4}, {4, 5}
    }, false);

    Test("One isolated node", 5, {
        {0, 1}, {1, 2}, {2, 3}
    }, false);

    Test("Zero isolated", 4, {
        {1, 2}, {2, 3}
    }, false);

    // Cycles
    Test("Triangle cycle", 3, {
        {0, 1}, {1, 2}, {2, 0}
    }, false);

    Test("Cycle in larger graph", 6, {
        {0, 1}, {1, 2}, {2, 3},
        {3, 1}, {3, 4}, {4, 5}
    }, false);

    Test("Two separate cycles", 6, {
        {0, 1}, {1, 2}, {2, 0},
        {3, 4}, {4, 5}, {5, 3}
    }, false);

    // Important: exactly n-1 edges, but NOT a tree
    Test("Cycle plus isolated node", 4, {
        {0, 1}, {1, 2}, {2, 0}
    }, false);

    Test("Cycle plus disconnected pair", 6, {
        {0, 1}, {1, 2}, {2, 0},
        {3, 4}, {4, 5}
    }, false);

    // Edge direction and ordering
    Test("Reversed edges", 5, {
        {1, 0}, {2, 1}, {3, 2}, {4, 3}
    }, true);

    Test("Unsorted edges", 6, {
        {5, 4}, {2, 1}, {4, 2},
        {1, 0}, {3, 4}
    }, true);

    Test("No edges with many nodes", 10, {}, false);

    // Larger valid tree
    vector<vector<int>> large;
    for (int i = 1; i < 100; i++) {
        large.push_back({i - 1, i});
    }
    Test("100-node chain", 100, large, true);

    // Same graph, one additional edge creates a cycle
    large.push_back({0, 99});
    Test("100-node cycle", 100, large, false);

    return 0;
}
