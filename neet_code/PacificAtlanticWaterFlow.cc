#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

struct flags{
    bool Pacific = false;
    bool Atlantic = false;
};

vector<vector<int>> PacificAtlantic(vector<vector<int>>& heights) {
    // Create parallel grid that holds 2 flags - Atlantic and Pacific.
    // init flags for frame cells (row: 0, n, || column: 0, n) by ocean adjacency, the rest are (0,0)
    // Run DFS for each cell in the frame of the grid (Meaning the cell has at least 1 flag up) 
    // DFS visit conditions:
    //  if the cell's flag that corresponds the flag of the initial cell's ocean isn't raised, raise it.
    //  otherwise - if the flag is already raised - end that path.
    // Run over the flag matrix one last time, add every valid two flag cell to the return list.

    vector<vector<flags>> reach;
    
    for (int i=0; i<heights.size(); i++){
        reach.push_back({});
        for (int j=0; j<heights[i].size(); j++){
            reach[i].push_back(flags{false, false});
            
            if (i == 0 || j == 0) reach[i][j].Pacific = true;
            if (i == heights.size()-1 || j == heights[i].size()-1) reach[i][j].Atlantic = true;
        }
    }

    for (int i=0; i<heights.size(); i++){
        for (int j=0; j<heights[i].size(); j++){
            cout << "flags at: [" << i << "," << j << "] - Atlantic = " << reach[i][j].Atlantic << " Pacific = " << reach[i][j].Pacific << "\n";       
        }
    }
    return {};
    /*
    stack<pair<int,int>> path;

    for (int i=0; i < heights.size(); i++){
        for (int j=0; j<heights[i].size(); j++){
            if (i == 0 || j == 0 || i == heights.size()-1 || j == heights[i].size()-1){ // Only border values
                path.push(pair{i,j});

                while (!path.empty()){

                }
            }
            
        }
    }

    */
};


int main(){
    vector<vector<int>> expected = {
    {0, 4},
    {1, 3},
    {1, 4},
    {2, 2},
    {3, 0},
    {3, 1},
    {4, 0}};

    PacificAtlantic(expected);
}

