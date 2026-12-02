#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        std::string program;
        file >> program;
        std::unordered_map<char, int> frequency;
        for (char ch : program) {
            frequency[ch]++;
        }
        const std::string WAYPOINTS{"roygbvroygbv"};
        const int WP_SZ = WAYPOINTS.size() / 2;
        int res{};
        int pos{};
        while (!frequency.empty()) {
            for (int i = pos + WP_SZ; i > 0; --i) {
                if (frequency.find(WAYPOINTS[i]) != frequency.end()) {
                    int distance{i - pos};
                    res += distance + (frequency[WAYPOINTS[i]] - 1) * WP_SZ;
                    frequency.erase(WAYPOINTS[i]);
                    pos = (pos + distance) % WP_SZ;
                    break;
                }
            }
        }
        std::cout << res << " @djngalja\n";
    }
    return 0;
}