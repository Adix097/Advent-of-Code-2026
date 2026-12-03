#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>

int countSquares(std::vector<std::vector<char>>& grid) {
    int result = 0;
    std::vector<std::pair<int, int>> trees;

    for (long unsigned int i = 0; i < grid.size(); ++i) {
        for (long unsigned int j = 0; j < grid[i].size(); ++j) {
            if (grid[i][j] == '#') { // ITS A TREE
                trees.push_back({i, j});
            }
        }
    }

    for (long unsigned int i = 0; i < trees.size(); ++i) {
        for (long unsigned int j = i + 1; j < trees.size(); ++j) {
            if (trees[i].first != trees[j].first) continue;
            int d = trees[j].second - trees[i].second;

            long unsigned int bottomRow = trees[i].first + d;
            if (bottomRow >= grid.size()) continue;

            if (grid[bottomRow][trees[i].second] == '#' && 
                grid[bottomRow][trees[j].second] == '#') {
                result++;
            }
        }
    }

    return result;
}

int main() {
    std::ifstream file("input.txt");

    std::vector<std::vector<char>> grid;
    std::string line;

    while (std::getline(file, line)) {
        std::vector<char> row(line.begin(), line.end());
        grid.push_back(row);
    }

    file.close();

    int result = countSquares(grid);
    std::cout << "Number of squares: " << result << std::endl;
    return 0;
}