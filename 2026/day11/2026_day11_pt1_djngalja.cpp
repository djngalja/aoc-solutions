#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>

std::vector<std::string> split(const std::string&);


int main() {
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        long acc{2026};
        for (std::string temp; std::getline(file, temp); ) {
            auto vec = split(temp);
            if (vec.size() == 9) {
                if (vec[7] == "<") {
                    if (acc >= std::stol(vec[8])) { continue; }
                } else {
                    if (acc <= std::stol(vec[8])) { continue; }
                }
            }
            if (vec[2] == "acc") { acc += std::stol(vec[4]); }
            else { acc = std::stol(vec[2]) - acc; }
        }
        std::cout << acc << " @djngalja\n";
    }
    return 0;
}


std::vector<std::string> split(const std::string& temp) {
    std::vector<std::string> res;
    std::istringstream str(temp);
    for (std::string substr; str >> substr; ) {
        res.push_back(substr);
    }
    return res;
}