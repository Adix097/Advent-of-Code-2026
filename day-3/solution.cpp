#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>

bool isTreeAt(const std::vector<std::vector<char>>& grid, int row, int col) {
    if (row < 0 || col < 0) return false;

    const auto unsignedRow = static_cast<std::size_t>(row);
    const auto unsignedCol = static_cast<std::size_t>(col);

    return unsignedRow < grid.size() && unsignedCol < grid[unsignedRow].size() && grid[unsignedRow][unsignedCol] == '#';
}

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

            int bottomRow = trees[i].first + d;
            if (isTreeAt(grid, bottomRow, trees[i].second) &&
                isTreeAt(grid, bottomRow, trees[j].second)) {
                result++;
            }
        }
    }

    return result;
}

int countSquaresRotated(const std::vector<std::vector<char>>& grid) {
    int result = 0;
    std::vector<std::pair<int, int>> trees;

    for (std::size_t i = 0; i < grid.size(); ++i) {
        for (std::size_t j = 0; j < grid[i].size(); ++j) {
            if (grid[i][j] == '#') { // ITS A TREE
                trees.push_back({static_cast<int>(i), static_cast<int>(j)});
            }
        }
    }

    for (std::size_t i = 0; i < trees.size(); ++i) {
        for (std::size_t j = i + 1; j < trees.size(); ++j) {

            int r1 = trees[i].first, c1 = trees[i].second;
            int r2 = trees[j].first, c2 = trees[j].second;

            int dr = r2 - r1;
            int dc = c2 - c1;

            // Other two corners
            int r3 = r1 - dc, c3 = c1 + dr;
            int r4 = r2 - dc, c4 = c2 + dr;

            if (trees[i] > std::pair<int, int>{r3, c3} || trees[i] > std::pair<int, int>{r4, c4}) {
                continue;
            }

            if (isTreeAt(grid, r3, c3) && 
                isTreeAt(grid, r4, c4)) {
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

    int result1 = countSquares(grid);
    int result2 = countSquaresRotated(grid);
    std::cout << "Number of squares (without rotation): " << result1 << std::endl;
    std::cout << "Number of squares (with rotation): " << result2 << std::endl;
    return 0;
}