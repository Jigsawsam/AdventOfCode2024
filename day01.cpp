#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cstdlib>



using namespace std;

// Function to read all lines from a file into a vector
vector<string> readInput(const string& filename) {
    vector<string> lines;
    ifstream file(filename);
    if (!file) {
        cerr << "Error: could not open " << filename << endl;
        return lines;
    }

    string line;
    while (getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

int main() {
    ifstream file("input/day01.txt");
    if (!file.is_open()) {
        cerr << "Error: could not open input/day01.txt" << endl;
        return 1;
    }

    vector<int> leftList;
    vector<int> rightList;
    int left, right;

    // Read both columns
    while (file >> left >> right) {
        leftList.push_back(left);
        rightList.push_back(right);
    }

    file.close();

    // Sort both lists
    sort(leftList.begin(), leftList.end());
    sort(rightList.begin(), rightList.end());
    // Calculate total distance
    long long totalDistance = 0;
    for (size_t i = 0; i < leftList.size(); ++i) {
        totalDistance += abs(leftList[i] - rightList[i]);
    }

    cout << "Total distance between the two lists: " << totalDistance << endl;

    return 0;
}
