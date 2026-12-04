#include <iostream>
#include <vector>
#include <string>
using namespace std;


void recurse(vector<vector<char>>& grid, int i, int j){
    if (!(i < grid.size() && i >= 0 && j < grid[i].size() && j >= 0) || grid[i][j] != '1') return;

    grid[i][j] = '0';

    recurse(grid, i+1, j);
    recurse(grid, i-1, j);
    recurse(grid, i, j-1);
    recurse(grid, i, j+1);
}


int numIslands(vector<vector<char>>& grid) {
    int count = 0;

    for (int i=0; i < grid.size(); i++){
        for (int j=0; j < grid[i].size(); j++){

            if (grid[i][j] == '1'){
                count++;
                recurse(grid, i, j);
            }

        }
    }

    return count;
};



void Test(const vector<string>& rows, int expected) {
    vector<vector<char>> grid;

    for (const string& row : rows) {
        grid.push_back(vector<char>(row.begin(), row.end()));
    }

    int actual = numIslands(grid);

    cout << (actual == expected ? "PASS" : "FAIL")
         << " | Expected: " << expected
         << " | Actual: " << actual << "\n";
}

int main() {
    // Single cell
    Test({"0"}, 0);
    Test({"1"}, 1);

    // All water / all land
    Test({"000", "000", "000"}, 0);
    Test({"111", "111", "111"}, 1);

    // Single row
    Test({"10101"}, 3);
    Test({"11111"}, 1);

    // Single column
    Test({"1", "0", "1", "0", "1"}, 3);
    Test({"1", "1", "1", "1"}, 1);

    // Diagonal connections DON'T count
    Test({"10", "01"}, 2);
    Test({"101", "010", "101"}, 5);

    // Standard examples
    Test({
        "11110",
        "11010",
        "11000",
        "00000"
    }, 1);

    Test({
        "11000",
        "11000",
        "00100",
        "00011"
    }, 3);

    // Multiple separate islands
    Test({
        "11011",
        "11011",
        "00000",
        "11100"
    }, 3);

    // One connected island with a hole
    Test({
        "11111",
        "10001",
        "11111"
    }, 1);

    // Snaking island
    Test({
        "11100",
        "00100",
        "00111",
        "00001"
    }, 1);

    // Larger checkerboard
    Test({
        "10101",
        "01010",
        "10101"
    }, 8);

    return 0;
}
