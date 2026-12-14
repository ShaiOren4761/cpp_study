#include <iostream>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <queue>

using namespace std;


int countComponents(int n, vector<vector<int>>& edges) {
    // Convert edge list to adj list
    unordered_map<int,vector<int>> adj_list;

    for (auto edge: edges){
        adj_list[edge[0]].push_back(edge[1]);
        adj_list[edge[1]].push_back(edge[0]);
    }
    
    // Traverse via BFS - discover a full component, check every vertex if they're in a discovered component.

    queue<int>to_visit;
    unordered_set<int>visited;
    int result = 0;

    for (int i = 0; i < n ; i++){
        if (visited.count(i)) continue;

        to_visit.push(i);
        visited.insert(i);

        while(!to_visit.empty()){

            for (int adj : adj_list[to_visit.front()]){
                if (visited.count(adj)) continue; // Don't visit a finalized vertex.
                
                to_visit.push(adj);
                visited.insert(adj); // mark nodes we've discovered immediately, prevent looping
            }
            
            to_visit.pop();
        }

        result++;
    }    
    

    return result;
};


void Test(const string& name, int n,
          vector<vector<int>> edges, int expected) {

    int actual = countComponents(n, edges);

    cout << (actual == expected ? "PASS" : "FAIL")
         << " | " << name
         << " | Expected: " << expected
         << " | Actual: " << actual << "\n";
}

int main() {
    // Official examples
    Test("Official example 1", 5, {
        {0, 1}, {1, 2}, {3, 4}
    }, 2);

    Test("Official example 2", 5, {
        {0, 1}, {1, 2}, {2, 3}, {3, 4}
    }, 1);

    // Basic cases
    Test("Two connected nodes", 2, {
        {0, 1}
    }, 1);

    Test("Three nodes, one edge", 3, {
        {0, 1}
    }, 2);

    Test("Single isolated vertex", 4, {
        {1, 2}
    }, 3);

    // Isolated vertices
    Test("Isolated node 0", 5, {
        {1, 2}, {2, 3}, {3, 4}
    }, 2);

    Test("Isolated last node", 5, {
        {0, 1}, {1, 2}, {2, 3}
    }, 2);

    Test("Several isolated nodes", 8, {
        {1, 2}, {3, 4}
    }, 6);

    Test("Only highest labels connected", 10, {
        {8, 9}
    }, 9);

    // Multiple components
    Test("Two separate chains", 6, {
        {0, 1}, {1, 2},
        {3, 4}, {4, 5}
    }, 2);

    Test("Three separate pairs", 6, {
        {0, 1}, {2, 3}, {4, 5}
    }, 3);

    Test("Mixed component sizes", 10, {
        {0, 1}, {1, 2}, {2, 3},
        {4, 5},
        {6, 7}, {7, 8}
    }, 4);

    // Cycles are legal
    Test("Triangle cycle", 3, {
        {0, 1}, {1, 2}, {2, 0}
    }, 1);

    Test("Square cycle", 4, {
        {0, 1}, {1, 2}, {2, 3}, {3, 0}
    }, 1);

    Test("Two disconnected cycles", 6, {
        {0, 1}, {1, 2}, {2, 0},
        {3, 4}, {4, 5}, {5, 3}
    }, 2);

    Test("Cycle and isolated node", 4, {
        {0, 1}, {1, 2}, {2, 0}
    }, 2);

    Test("Cycle and separate chain", 7, {
        {0, 1}, {1, 2}, {2, 0},
        {3, 4}, {4, 5}, {5, 6}
    }, 2);

    Test("Multiple cycles, connected", 6, {
        {0, 1}, {1, 2}, {2, 0},
        {2, 3}, {3, 4}, {4, 2},
        {4, 5}
    }, 1);

    // Edge order and traversal
    Test("Reversed edges", 5, {
        {1, 0}, {2, 1}, {3, 2}, {4, 3}
    }, 1);

    Test("Unsorted edges", 6, {
        {5, 4}, {2, 1}, {4, 2},
        {1, 0}, {3, 4}
    }, 1);

    Test("Start from middle vertex", 5, {
        {2, 3}, {2, 1}, {1, 0}, {3, 4}
    }, 1);

    Test("Late connection joins components", 6, {
        {0, 1}, {1, 2}, {3, 4},
        {4, 5}, {2, 3}
    }, 1);

    // Dense graphs
    Test("Fully connected K4", 4, {
        {0, 1}, {0, 2}, {0, 3},
        {1, 2}, {1, 3}, {2, 3}
    }, 1);

    Test("Diamond with isolated vertex", 5, {
        {0, 1}, {0, 2}, {1, 3}, {2, 3}
    }, 2);

    // Edge-count traps
    Test("E = V-1 but disconnected", 4, {
        {0, 1}, {1, 2}, {2, 0}
    }, 2);

    Test("More edges than vertices", 4, {
        {0, 1}, {0, 2}, {0, 3},
        {1, 2}, {1, 3}, {2, 3}
    }, 1);

    // Stress: 2000-node chain
    vector<vector<int>> chain;
    for (int i = 1; i < 2000; i++) {
        chain.push_back({i - 1, i});
    }
    Test("2000-node chain", 2000, chain, 1);

    // Stress: two 1000-node chains
    vector<vector<int>> twoChains;
    for (int i = 1; i < 2000; i++) {
        if (i != 1000) {
            twoChains.push_back({i - 1, i});
        }
    }
    Test("Two 1000-node chains", 2000, twoChains, 2);

    // Stress: many isolated vertices
    Test("1998 isolated vertices", 2000, {
        {0, 1}
    }, 1999);

    // Stress: dense connected graph
    vector<vector<int>> dense;
    for (int i = 0; i < 100; i++) {
        for (int j = i + 1; j < 100; j++) {
            dense.push_back({i, j});
        }
    }
    Test("Complete graph K100", 100, dense, 1);

    // Extra robustness tests (empty edge list)
    // Outside NeetCode's stated edges.length >= 1 constraint.
    Test("Single node, no edges", 1, {}, 1);
    Test("Five nodes, no edges", 5, {}, 5);
    Test("2000 nodes, no edges", 2000, {}, 2000);

    return 0;
}


