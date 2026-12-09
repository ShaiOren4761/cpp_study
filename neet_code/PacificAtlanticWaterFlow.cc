#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct flags{
    bool Pacific = false;
    bool Atlantic = false;
};


pair<int,int> directions[4] = {{1,0},{-1,0},{0,-1},{0,1}};


bool ValidMove(vector<vector<int>>& heights, int i, int j, int next_i, int next_j){
    // Valid index and correct height difference
    if ((next_i >= 0 && next_i < heights.size()) && (next_j >=0 && next_j < heights[i].size())
            && (heights[i][j] < heights[next_i][next_j])) return true;
    return false;
}


void DFS(vector<vector<int>>& heights, vector<vector<flags>>& reach, int i, int j){
    // DFS visit conditions:
    //  if the cell's flag that corresponds the flag of the initial cell's ocean isn't raised, raise it.
    //  otherwise - if the flag is already raised - end that path.
    
    for (auto direction : directions){
        if (ValidMove(heights, i, j, i+direction.first, j+direction.second)){
            auto current_reach = &reach[i][j];
            auto next_reach = &reach[i+direction.first][j+direction.second];

            if (current_reach->Atlantic && current_reach->Pacific){ // Both Oceans Corner Edge Case
                if (current_reach->Atlantic != next_reach->Atlantic && current_reach->Pacific != next_reach->Pacific) {
                    next_reach->Atlantic += current_reach->Atlantic;
                    next_reach->Pacific += current_reach->Pacific;
                    DFS(heights, reach, i+direction.first, j+direction.second); 
                }
            }
            else if (current_reach->Atlantic){ // Atlantic DFS
                if (current_reach->Atlantic != next_reach->Atlantic) {
                        next_reach->Atlantic += current_reach->Atlantic;
                        DFS(heights, reach, i+direction.first, j+direction.second); 
                }
            }
            else{ // Pacific DFS
                if (current_reach->Pacific != next_reach->Pacific) {
                        next_reach->Pacific += current_reach->Pacific;
                        DFS(heights, reach, i+direction.first, j+direction.second); 
                }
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
    
    // Run DFS for each cell in the frame of the grid (Meaning the cell has at least 1 flag up) 
    // DFS visit conditions:
    //  if the next cell's height is higher, it can connect to the current path. Raise flag of start ocean.
    //  otherwise - if the flag is already raised - end that path.

    for (int i=0; i < heights.size(); i++){
        for (int j=0; j<heights[i].size(); j++){
            if (i == 0 || j == 0 || i == heights.size()-1 || j == heights[i].size()-1){ // Only border values
                DFS(heights, reach, i, j);
            }
        }
    }
    
    // Run over the flag matrix one last time, add every valid two flag cell to the return list.
    vector<vector<int>> result;
    for (int i=0; i < heights.size(); i++){
        for (int j=0; j<heights[i].size(); j++){
            if (reach[i][j].Atlantic && reach[i][j].Pacific) result.push_back({i,j});
        }
    }
    
    return result;
};


void PrintCoords(const vector<vector<int>>& coords) {
    cout << "[";
    for (int i = 0; i < (int)coords.size(); i++) {
        if (i) cout << ", ";
        cout << "[" << coords[i][0] << "," << coords[i][1] << "]";
    }
    cout << "]";
}

void Test(const string& name,
          vector<vector<int>> heights,
          vector<vector<int>> expected) {

    vector<vector<int>> actual = PacificAtlantic(heights);

    // Order of coordinates doesn't matter
    sort(actual.begin(), actual.end());
    sort(expected.begin(), expected.end());

    bool passed = (actual == expected);

    cout << (passed ? "PASS" : "FAIL")
         << " | " << name << "\n";

    if (!passed) {
        cout << "  Expected: ";
        PrintCoords(expected);
        cout << "\n  Actual:   ";
        PrintCoords(actual);
        cout << "\n";
    }
}

int main() {
    // Official example
    Test("Example 1",
        {
            {1, 2, 2, 3, 5},
            {3, 2, 3, 4, 4},
            {2, 4, 5, 3, 1},
            {6, 7, 1, 4, 5},
            {5, 1, 1, 2, 4}
        },
        {
            {0, 4}, {1, 3}, {1, 4},
            {2, 2}, {3, 0}, {3, 1}, {4, 0}
        }
    );

    // Single cell touches both oceans
    Test("Single cell",
        {{1}},
        {{0, 0}}
    );

    // Every cell touches both oceans
    Test("Single row",
        {{1, 2, 3, 4}},
        {{0, 0}, {0, 1}, {0, 2}, {0, 3}}
    );

    Test("Single column",
        {{1}, {2}, {3}, {4}},
        {{0, 0}, {1, 0}, {2, 0}, {3, 0}}
    );

    // Equal heights permit movement
    Test("All equal",
        {
            {1, 1, 1},
            {1, 1, 1},
            {1, 1, 1}
        },
        {
            {0, 0}, {0, 1}, {0, 2},
            {1, 0}, {1, 1}, {1, 2},
            {2, 0}, {2, 1}, {2, 2}
        }
    );

    // Directional flow matters
    Test("Descending heights",
        {
            {9, 8, 7},
            {8, 7, 6},
            {7, 6, 5}
        },
        {
            {0, 0}, {0, 1}, {0, 2},
            {1, 0}, {2, 0}
        }
    );

    // High center drains into both oceans
    Test("High center",
        {
            {1, 2, 3},
            {2, 9, 2},
            {3, 2, 1}
        },
        {
            {0, 2}, {1, 1}, {2, 0}
        }
    );

    // Center is isolated by higher neighbors
    Test("Low center",
        {
            {9, 9, 9},
            {9, 1, 9},
            {9, 9, 9}
        },
        {
            {0, 0}, {0, 1}, {0, 2},
            {1, 0},         {1, 2},
            {2, 0}, {2, 1}, {2, 2}
        }
    );

    // Paths change direction repeatedly
    Test("Zigzag",
        {
            {1, 5, 5, 5},
            {2, 3, 4, 5},
            {9, 8, 7, 6},
            {1, 2, 3, 4}
        },
        {
            {0, 1}, {0, 2}, {0, 3},
            {1, 3},
            {2, 0}, {2, 1}, {2, 2}, {2, 3},
            {3, 0}, {3, 1}, {3, 2}, {3, 3}
        }
    );

    return 0;
}


