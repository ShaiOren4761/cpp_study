#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};

Node* cloneGraph(Node* node) {
    if (node == nullptr) return nullptr;
    
    // init root
    Node* root = new Node(node->val); // root copied

    // init adj queue + seen map
    queue<Node*> old_adj{};
    queue<Node*> new_adj{};
 
    old_adj.push(node);
    new_adj.push(root);

    unordered_map<Node*, Node*> seen{{node, root}}; // input graph node ptr : copy graph node ptr

    // loop: visit adj list FIFO. add adj to queue if not in seen.
    while (!old_adj.empty()){
        
        for (Node* n: old_adj.front()->neighbors) {
            if (seen.count(n)){ // Node already exists, copy it's ptr into adj list
                new_adj.front()->neighbors.push_back(seen[n]);
            }
            else{ // Create new node for adj of current node, init empty adj list
                Node* n_cpy = new Node(n->val);            
                new_adj.front()->neighbors.push_back(n_cpy);

                old_adj.push(n);
                new_adj.push(n_cpy);
                seen[n] = n_cpy;
            }
        }
        
        old_adj.pop();
        new_adj.pop();
    }

    return root;
}




void Test(const string& name, const vector<vector<int>>& adj) {
    int n = adj.size();

    // Build original graph (node values: 1, 2, ..., n)
    vector<Node*> original;
    for (int i = 0; i < n; i++) {
        original.push_back(new Node(i + 1));
    }

    for (int i = 0; i < n; i++) {
        for (int neighbor : adj[i]) {
            original[i]->neighbors.push_back(original[neighbor - 1]);
        }
    }

    // YOUR FUNCTION
    Node* cloned = cloneGraph(n == 0 ? nullptr : original[0]);

    bool passed = true;
    unordered_set<Node*> originalPtrs(original.begin(), original.end());
    unordered_set<Node*> visited;
    unordered_map<int, Node*> clonedByValue;
    queue<Node*> q;

    if (n == 0) {
        passed = (cloned == nullptr);
    } else if (cloned == nullptr) {
        passed = false;
    }

    if (cloned) q.push(cloned);

    // BFS through cloned graph
    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

        if (!visited.insert(curr).second) continue;

        // Cloned nodes must not be original nodes
        if (originalPtrs.count(curr)) passed = false;

        if (curr->val < 1 || curr->val > n) {
            passed = false;
            continue;
        }

        // Each original value must correspond to exactly one clone
        if (clonedByValue.count(curr->val) &&
            clonedByValue[curr->val] != curr) {
            passed = false;
        }
        clonedByValue[curr->val] = curr;

        vector<int> actualNeighbors;

        for (Node* neighbor : curr->neighbors) {
            if (!neighbor) {
                passed = false;
                continue;
            }

            actualNeighbors.push_back(neighbor->val);
            q.push(neighbor);
        }

        vector<int> expectedNeighbors = adj[curr->val - 1];

        sort(actualNeighbors.begin(), actualNeighbors.end());
        sort(expectedNeighbors.begin(), expectedNeighbors.end());

        if (actualNeighbors != expectedNeighbors) {
            passed = false;
        }
    }

    if ((int)clonedByValue.size() != n) passed = false;

    cout << (passed ? "PASS" : "FAIL")
         << " | " << name
         << " | Nodes: " << n << '\n';

    // Clean up allocated nodes, avoiding double deletion
    for (Node* node : visited) {
        if (!originalPtrs.count(node)) delete node;
    }

    for (Node* node : original) delete node;
}

int main() {
    Test("Empty graph", {});

    Test("Single node", {
        {}
    });

    Test("Two connected nodes", {
        {2},
        {1}
    });

    Test("Triangle", {
        {2, 3},
        {1, 3},
        {1, 2}
    });

    Test("Square cycle", {
        {2, 4},
        {1, 3},
        {2, 4},
        {1, 3}
    });

    Test("Linear chain", {
        {2},
        {1, 3},
        {2, 4},
        {3}
    });

    Test("Star graph", {
        {2, 3, 4, 5},
        {1},
        {1},
        {1},
        {1}
    });

    Test("Multiple cycles", {
        {2, 3},
        {1, 3, 4},
        {1, 2, 4},
        {2, 3}
    });

    return 0;
}


