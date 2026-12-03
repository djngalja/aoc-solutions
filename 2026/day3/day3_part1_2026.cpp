#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        std::vector<std::string> matrix;
        for (std::string temp; file >> temp; ) {
            matrix.push_back(temp);  
        }
        int res{};
        const int Y = matrix[0].size();
        const int X = matrix.size();
        for (int x = 0; x < X - 1; ++x) {
            for (int left_y = 0; left_y < Y - 1; ++left_y) {
                if (matrix[x][left_y] != '#') {
                    continue;
                }
                for (int right_y = left_y + 1; right_y < Y; ++right_y) {
                    if (matrix[x][right_y] != '#') {
                        continue;
                    }
                    int sz = right_y - left_y;
                    if (x + sz < X && matrix[x + sz][left_y] == '#' && matrix[x + sz][right_y] == '#') {
                        ++res;
                    }
                }
            }
        }
        std::cout << res << " @djngalja\n";
    }
    return 0;
}