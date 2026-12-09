#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

struct flags{
    bool Pacific = false;
    bool Atlantic = false;
};

struct {
    pair<int,int> direction[4] = {{1,0},{-1,0},{0,-1},{0,1}};
} directions;


bool ValidMove(vector<vector<int>>& heights, int i, int j, int next_i, int next_j){
    // Valid index and correct height difference
    if ((next_i >= 0 || next_i < heights.size()) && (next_j >=0 || next_j < heights[i].size()) && (heights[i][j] < heights[next_i][next_j])) return true;
    return false;
}


void DFS(vector<vector<int>>& heights, vector<vector<flags>>& reach, int i, int j){
    // DFS visit conditions:
    //  if the cell's flag that corresponds the flag of the initial cell's ocean isn't raised, raise it.
    //  otherwise - if the flag is already raised - end that path.

    for (auto direction : directions.direction){ // COME ON MAN FINISH IT. JUST ITERATE OVER THE DIRECTIONS FOR DFS. THAT'S IT. GOD.

    }
    // up
    if (ValidMove(heights, i, j, i+1, j)){
        if (reach[i][j].Atlantic && reach[i][j].Pacific){ // Both Oceans Corner Edge Case
            if (reach[i][j].Atlantic != reach[i+1][j].Atlantic && reach[i][j].Pacific != reach[i+1][j].Pacific) {
                reach[i+1][j].Atlantic += reach[i][j].Atlantic;
                reach[i+1][j].Pacific += reach[i][j].Pacific;
                DFS(heights, reach, i+1, j); 
            }
        }
        else if (reach[i][j].Atlantic){ // Atlantic DFS
            if (reach[i][j].Atlantic != reach[i+1][j].Atlantic) {
                    reach[i+1][j].Atlantic += reach[i][j].Atlantic;
                    DFS(heights, reach, i+1, j); 
            }
        }
        else{ // Pacific DFS
            if (reach[i][j].Pacific != reach[i+1][j].Pacific) {
                    reach[i+1][j].Pacific += reach[i][j].Pacific;
                    DFS(heights, reach, i+1, j); 
            }
        }
        
    
    }
}
    

vector<vector<int>> PacificAtlantic(vector<vector<int>>& heights) {

    // Create parallel grid that holds 2 flags - Atlantic and Pacific.
    // init flags for frame cells (row: 0, n, || column: 0, n) by ocean adjacency, the rest are (0,0)
    vector<vector<flags>> reach;
    
    for (int i=0; i<heights.size(); i++){
        reach.push_back({});
        for (int j=0; j<heights[i].size(); j++){
            reach[i].push_back(flags{false, false});
            
            if (i == 0 || j == 0) reach[i][j].Pacific = true;
            if (i == heights.size()-1 || j == heights[i].size()-1) reach[i][j].Atlantic = true;
        }
    }
    /*
    for (int i=0; i<heights.size(); i++){
        for (int j=0; j<heights[i].size(); j++){
            cout << "flags at: [" << i << "," << j << "] - Atlantic = " << reach[i][j].Atlantic << " Pacific = " << reach[i][j].Pacific << " Height = " << heights[i][j] << "\n";       
        }
    }
    return {};
    */

    // Run DFS for each cell in the frame of the grid (Meaning the cell has at least 1 flag up) 
    // DFS visit conditions:
    //  if the cell's flag that corresponds the flag of the initial cell's ocean isn't raised, raise it.
    //  otherwise - if the flag is already raised - end that path.
    // Run over the flag matrix one last time, add every valid two flag cell to the return list.

    vector<vector<int>> result;

    for (int i=0; i < heights.size(); i++){
        for (int j=0; j<heights[i].size(); j++){
            if (i == 0 || j == 0 || i == heights.size()-1 || j == heights[i].size()-1){ // Only border values
                DFS(heights, reach, i, j);
            }
        }
    }
    
    return result;
};


int main(){
vector<vector<int>> heights = {
    {1, 2, 2, 3, 5},
    {3, 2, 3, 4, 4},
    {2, 4, 5, 3, 1},
    {6, 7, 1, 4, 5},
    {5, 1, 1, 2, 4}
};

    PacificAtlantic(heights);
}

