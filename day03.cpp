#include <iostream>
#include <fstream>
#include <string>
#include <regex>

int main() {
    std::ifstream file("input/day03.txt");
    if (!file) {
        std::cerr << "Error: could not open day03.txt" << std::endl;
        return 1;
    }
    // Read the entire file content into a string
    std::string content((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
    file.close();
    // Define the regex pattern to match "mul(x,y)" where x and y are integers between 0 and 255
    std::regex pattern(R"(mul\((\d{1,3}),(\d{1,3})\))");
    std::smatch match;
    long long total = 0;
    // Iterate over all matches in the content
    auto it = content.cbegin();
    while (std::regex_search(it, content.cend(), match, pattern)) {
        int x = std::stoi(match[1]);
        int y = std::stoi(match[2]);
        total += x * y;
        it = match.suffix().first;
    }

    std::cout << "Sum of all valid multiplications: " << total << std::endl;
    return 0;
}
