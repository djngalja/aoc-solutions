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
        for (int left_y = 0; left_y < Y - 1; ++left_y) {
            for (int left_x = 0; left_x < X - 1; ++left_x) {
                if (matrix[left_x][left_y] != '#') { continue; }
                for (int right_x = 0; right_x <= left_x; ++right_x) {
                    for (int right_y = left_y + 1; right_y < Y; ++right_y) {
                        if (matrix[right_x][right_y] != '#') { continue; }
                        int dist0 = left_x - right_x;
                        int dist1 = right_y - left_y;
                        int x0 = right_x + dist1;
                        int y0 = right_y + dist0;
                        int x1 = x0 + dist0;
                        int y1 = y0 - dist1;
                        if (x0 >= X || y0 >= Y || x1 >= X || y1 < 0) { continue; }
                        if (matrix[x0][y0] == '#' && matrix[x1][y1] == '#') {
                            ++res;
                        }
                    }
                }
            }
        }
        std::cout << res << " @djngalja\n";
    }
    return 0;
}