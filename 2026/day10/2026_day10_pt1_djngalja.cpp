#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <queue>

struct Pos {int x; int y; };
typedef std::vector<std::vector<char>> matrix;

int dfs(const matrix&, const Pos&, const Pos&);


int main() {
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        std::vector<matrix> grids;
        matrix temp_grid;
        for (std::string temp; std::getline(file, temp); ) {
            if (temp.size() == 0) {
                grids.push_back(temp_grid);
                temp_grid.clear();
            } else {
                std::vector<char> temp_vec;
                for (char ch : temp) {
                    temp_vec.push_back(ch);
                }
                temp_grid.push_back(temp_vec);
            }
        }
        grids.push_back(temp_grid);

        std::vector<std::vector<Pos>> robot_positions;
        std::vector<std::vector<Pos>> shelter_positions;
        for (const auto& grid: grids) {
            std::vector<Pos> robots;
            std::vector<Pos> shelters;
            const int SZX = grid.size();
            const int SZY = grid[0].size();
            for (int i = 0; i < SZX; ++i) {
                for (int j = 0; j < SZY; ++j) {
                    if (grid[i][j] == '@') {
                        robots.push_back(Pos{i, j});
                    }
                    if (grid[i][j] == 'S') {
                        shelters.push_back(Pos{i, j});
                    }
                }
            }
            robot_positions.push_back(robots);
            shelter_positions.push_back(shelters);
        }

        long res{1};
        for (size_t i = 0; i < grids.size(); ++i) {
            long sum{};
            for (size_t j = 0; j < robot_positions[i].size(); ++j) {
                sum += dfs(grids[i], robot_positions[i][j], shelter_positions[i][j]);
            }
            res *= sum;
        }
        std::cout << res << " @djngalja\n";
    }
    return 0;
}


int dfs(const matrix& grid, const Pos& start, const Pos& end) {
    const int SZX = grid.size();
    const int SZY = grid[0].size();
    const std::vector<Pos> dirs = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} };
    int res{};
    std::vector<std::vector<int>> dist(SZX, std::vector<int>(SZY, -1));
    dist[start.x][start.y] = 0;
    std::queue<Pos> q;
    q.push(start);
    while (!q.empty()) {
        Pos curr = q.front();
        q.pop();
        if (curr.x == end.x && curr.y == end.y) {
            return dist[curr.x][curr.y];
        }
        for (const auto& dir : dirs) {
            int new_x = curr.x + dir.x;
            int new_y = curr.y + dir.y;
            if (new_x < 0 || new_x >= SZX || new_y < 0 || new_y >= SZY) { continue; }
            if (grid[new_x][new_y] == '#') { continue; }
            if (dist[new_x][new_y] == -1) {
                dist[new_x][new_y] = dist[curr.x][curr.y] + 1;
                q.push(Pos{new_x, new_y});
            }
        }
    }
    return res;
}