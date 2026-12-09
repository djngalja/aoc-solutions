#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

int above_state(const std::vector<std::string>&, int, int);
int below_state(const std::vector<std::string>&, int, int);
int left_state(const std::vector<std::string>&, int, int);
int right_state(const std::vector<std::string>&, int, int);
int deduce_trace(std::vector<std::string>&, int, int);


int main() {
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        std::vector<std::string> grid;
        for (std::string temp; file >> temp; ) {
            grid.push_back(temp);
        }
        int changes{};
        while (true) {
            for (size_t i = 0; i < grid.size(); ++i) {
                for (size_t j = 0; j < grid[0].size(); ++j) {
                    if (grid[i][j] != '.') { continue; }
                    changes += deduce_trace(grid, i, j);
                }
            }
            if (!changes) { break; }
            changes = 0;
        }
        long res{};
        std::unordered_map<char, int> dict = {
            {'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}
        };
        for (size_t i = 0; i < grid.size(); ++i) {
            for (size_t j = 0; j < grid[0].size(); ++j) {
                char ch = grid[i][j];
                if (ch == '.' || ch == '#') { continue; }
                res += dict[ch] * (1 + i + 1000 * j);
            }
        }
        std::cout << res << " @djngalja\n";
    }
    return 0;
}


int above_state(const std::vector<std::string>& grid, int x, int y) {
    if (x == 0) { return 0; }
    char ch = grid[x - 1][y];
    if (ch == '-' || ch == 'L' || ch == 'J' || ch == '#') { return 0; }
    if (ch == 'F' || ch == '7' || ch == '|') { return 1; }
    return 2; // 0 --> closed; 1 --> open; 2 --> unknown
}

int below_state(const std::vector<std::string>& grid, int x, int y) {
    if (x == grid.size() - 1) { return 0; }
    char ch = grid[x + 1][y];
    if (ch == 'F' || ch == '7' || ch == '-' || ch == '#') { return 0; }
    if (ch == '|' || ch == 'L' || ch == 'J') { return 1; }
    return 2; // 0 --> closed; 1 --> open; 2 --> unknown
}

int left_state(const std::vector<std::string>& grid, int x, int y) {
    if (y == 0) { return 0; }
    char ch = grid[x][y - 1];
    if (ch == '7' || ch == '|' || ch == 'J' || ch == '#') { return 0; }
    if (ch == 'F' || ch == '-' || ch == 'L') { return 1; }
    return 2; // 0 --> closed; 1 --> open; 2 --> unknown
}

int right_state(const std::vector<std::string>& grid, int x, int y) {
    if (y == grid[0].size() - 1) { return 0; }
    char ch = grid[x][y + 1];
    if (ch == 'F' || ch == '|' || ch == 'L' || ch == '#') { return 0; }
    if (ch == '7' || ch == '-' || ch == 'J') { return 1; }
    return 2; // 0 --> closed; 1 --> open; 2 --> unknown
}

int deduce_trace(std::vector<std::string>& grid, int x, int y) {
    int above = above_state(grid, x, y);
    int below = below_state(grid, x, y);
    int right = right_state(grid, x, y);
    int left = left_state(grid, x, y);
    if ((!above && !left) || (right == 1 && below == 1)) {
        grid[x][y] = 'F';
    } else if ((!above && !right) || (left == 1 && below == 1)) {
        grid[x][y] = '7';
    } else if ((!above && !below) || (left == 1 && right == 1)) {
        grid[x][y] = '-';
    } else if ((!left && !right) || (above == 1 && below == 1)) {
        grid[x][y] = '|';
    } else if ((!left && !below) || (above == 1 && right == 1)) {
        grid[x][y] = 'L';
    } else  if ((!right && !below) || (above == 1 && left == 1)) {
        grid[x][y] = 'J';
    }
    return grid[x][y] == '.' ? 0 : 1;
}