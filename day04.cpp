#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

const string TARGET = "XMAS";

// Directions: N, NE, E, SE, S, SW, W, NW
const int dr[8] = {-1, -1, 0, 1, 1, 1, 0, -1};
const int dc[8] = {0, 1, 1, 1, 0, -1, -1, -1};

// Check if a word exists starting at (r, c) in a given direction
bool checkWord(const vector<string>& grid, int r, int c, int dir, const string& word) {
    int rows = grid.size();
    int cols = grid[0].size();

    for (int i = 0; i < (int)word.size(); ++i) {
        int nr = r + dr[dir] * i;
        int nc = c + dc[dir] * i;
        // Out of bounds
        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) return false;
        // Character mismatch
        if (grid[nr][nc] != word[i]) return false;
    }
    return true;
}

int main() {
    ifstream file("input/day04.txt");
    if (!file.is_open()) {
        cerr << "Error: could not open input/day04.txt" << endl;
        return 1;
    }

    vector<string> grid;
    string line;

    // Read grid
    while (getline(file, line)) {
        if (!line.empty())
            grid.push_back(line);
    }

    file.close();

    long long count = 0;

    // Check every position in all 8 directions
    for (int r = 0; r < (int)grid.size(); ++r) {
        for (int c = 0; c < (int)grid[0].size(); ++c) {
            for (int d = 0; d < 8; ++d) {
                if (checkWord(grid, r, c, d, TARGET))
                    count++;
            }
        }
    }

    cout << "Total occurrences of 'XMAS': " << count << endl;

    return 0;
}
