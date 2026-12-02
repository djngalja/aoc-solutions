#include <fstream>
#include <iostream>
#include <string>

int main() {
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        std::string program;
        file >> program;
        const std::string WAYPOINTS{"roygbvroygbv"};
        const int WP_SZ = WAYPOINTS.size();
        int res{};
        int pos{1};
        for (char ch : program) {
            int steps{};
            for (; pos < WP_SZ; ++pos) {
                ++steps;
                if (WAYPOINTS[pos] == ch) {
                    res += steps;
                    break;
                }
            }
            ++pos;
            pos %= (WP_SZ / 2);
        }
        std::cout << res << " @djngalja\n";
    }
    return 0;
}