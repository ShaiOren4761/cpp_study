#include <iostream>
#include <vector>
#include <unordered_set>
#include <unordered_map>

using namespace std;

bool BFS(unordered_map<int,vector<int>> adj_list){
    
}


bool validTree(int n, vector<vector<int>>& edges) {
    // DAG has E = V - 1 edges. Check for that first.
    if (edges.size() != n-1) return false;

    // Convert edge list to adj list
    unordered_map<int,vector<int>> adj_list;

    for (auto edge: edges){
        adj_list[edge[0]].push_back(edge[1]);
        adj_list[edge[1]].push_back(edge[0]);
    }
    
    // Traverse via BFS - tracking nodes in-progress and finalized nodes
    // Trying to visit an in-progress node means a cycle exists, return false.

    return BFS(adj_list);
};


int main(){
    vector<vector<int>> edges = {{0,1},{0,2},{0,3},{1,4}};
    validTree(5,edges);
    return 0;
}