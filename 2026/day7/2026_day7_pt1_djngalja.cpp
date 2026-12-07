#include <fstream>
#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>
#include <vector>
#include <sstream>

struct Position { int x; int y; };

std::vector<std::string> split_string(const std::string&);
Position split_pos_string(const std::string&);


int main() {
    const std::string TARGET{"SHOVEL"};
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        std::queue<std::vector<std::string>> q;
        std::unordered_map<std::string, Position> coordinates;
        for (std::string temp; std::getline(file, temp); ) {
            auto strings = split_string(temp);
            if (strings[2] == "at") {
                coordinates[strings[0]] = split_pos_string(strings[3]);
            } else {
                q.push(strings);
            }
        }
        while (!q.empty()) {
            std::vector<std::string> vec = std::move(q.front());
            q.pop();
            Position new_pos{-1, -1};
            if (vec.size() == 5) {
                if (coordinates.find(vec[4]) != coordinates.end()) {
                    Position adj = split_pos_string(vec[2]);
                    new_pos.x = coordinates[vec[4]].x + adj.x;
                    new_pos.y = coordinates[vec[4]].y + adj.y;
                }
            } else {
                if (coordinates.find(vec[3]) != coordinates.end() 
                    && coordinates.find(vec[5]) != coordinates.end()) {
                        int dx = std::abs(coordinates[vec[3]].x - coordinates[vec[5]].x) / 2;
                        int dy = std::abs(coordinates[vec[3]].y - coordinates[vec[5]].y) / 2;
                        new_pos.x = std::min(coordinates[vec[3]].x, coordinates[vec[5]].x) + dx;
                        new_pos.y = std::min(coordinates[vec[3]].y, coordinates[vec[5]].y) + dy;
                    }
            }
            if (new_pos.x == -1) {
                q.push(vec);
            } else {
                coordinates[vec[0]] = new_pos;
                if (vec[0] == TARGET) { break; }
            }
        }
        std::cout << coordinates[TARGET].x << ',' << coordinates[TARGET].y << " @djngalja\n";
    }
    return 0;
}


std::vector<std::string> split_string(const std::string& line) {
    std::vector<std::string> res;
    std::istringstream str(line);
    for (std::string temp; str >> temp; ) {
        res.push_back(temp);
    }
    return res;
}

Position split_pos_string(const std::string& str) {
    int pos_comma = str.find(",");
    int x = std::stoi(str.substr(0, pos_comma));
    int y = std::stoi(str.substr(pos_comma + 1));
    return {x, y};
}