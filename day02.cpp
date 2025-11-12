#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>
using namespace std;

// Function to check if a report is safe
bool isSafeReport(const vector<int>& levels) {
    if (levels.size() < 2) return false;
    // Determine the initial direction
    bool increasing = levels[1] > levels[0];
    bool decreasing = levels[1] < levels[0];

    if (!increasing && !decreasing) return false;
    // Check differences and direction consistency
    for (size_t i = 1; i < levels.size(); ++i) {
        int diff = abs(levels[i] - levels[i - 1]);

        // Difference must be between 1 and 3
        if (diff < 1 || diff > 3) return false;

        // Direction must remain consistent
        if (increasing && levels[i] < levels[i - 1]) return false;
        if (decreasing && levels[i] > levels[i - 1]) return false;
    }
    return true;
}

int main() {
    ifstream file("input/day02.txt");
    if (!file.is_open()) {
        cerr << "Error: could not open input/day02.txt" << endl;
        return 1;
    }

    string line;
    int safeCount = 0;
    // Read each line and process the report
    while (getline(file, line)) {
        stringstream ss(line);
        vector<int> levels;
        int n;
        while (ss >> n) {
            levels.push_back(n);
        }

        if (isSafeReport(levels)) {
            safeCount++;
        }
    }

    cout << "Number of safe reports: " << safeCount << endl;

    return 0;
}
