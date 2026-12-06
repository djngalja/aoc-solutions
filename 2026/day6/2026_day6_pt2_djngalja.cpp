#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <queue>
#include <unordered_set>
#include <algorithm>

typedef std::unordered_map<int, std::unordered_set<int>> umiusi;

struct Coordinates { int x; int y; };

void read_line(const std::string&, umiusi&);
std::vector<int> bfs(umiusi&, int, int);
void adjust_paths(std::vector<int>&, std::vector<int>&);
int find_common_id(umiusi&, int, int, int);
std::vector<std::vector<int>> build_grid(umiusi&, std::vector<int>&, std::vector<int>&);


int main() {
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        umiusi adj;
        for (std::string temp; file >> temp; ) {
            read_line(temp, adj);
        }
        std::vector<int> edges;
        for (const auto& a : adj) {
            if (a.second.size() == 2) {
                edges.push_back(a.first);
            }
        }
        std::vector<std::vector<int>> grid;
        auto path1 = bfs(adj, edges[0], edges[1]);
        auto path2 = bfs(adj, edges[0], edges[2]);
        if (path1.size() == path2.size()) {
            grid = build_grid(adj, path1, path2);
        } else {
            auto path3 = bfs(adj, edges[0], edges[3]);
            if (path1.size() < path2.size()) {
                grid = build_grid(adj, path1, path3);
            } else {
                grid = build_grid(adj, path2, path3);
            }
        }
        int sz = grid.size();
        Coordinates my1{-1, -1};
        Coordinates my2026{-1, -1};
        for (int i = 0; i < sz; ++i) {
            for (int j = 0; j < sz; ++j) {
                if (grid[i][j] == 1) {
                    my1.x = i;
                    my1.y = j;
                } else if (grid[i][j] == 2026) {
                    my2026.x = i;
                    my2026.y = j;
                }
                if (my1.x != -1 && my2026.x != -1) { break; }
            }
        }
        const Coordinates REAL1 = {47, 30};
        int x = REAL1.x - my1.x + my2026.x;
        int y = REAL1.y - my1.y + my2026.y;
        std::cout << x << ',' << y << " @djngalja\n";
    }
    return 0;
}


void read_line(const std::string& str, umiusi& adj) {
    std::string temp;
    int key{};
    for (char ch : str) {
        if (ch == '-') {
            key = std::stoi(temp);
            temp.clear();
            continue;
        } else if (ch == ',') {
            int val = std::stoi(temp);
            adj[key].insert(val);
            adj[val].insert(key);
            temp.clear();
            continue; 
        }
        temp += ch;
    }
    int val = std::stoi(temp);
    adj[key].insert(val);
    adj[val].insert(key);
}

std::vector<int> bfs(umiusi& adj, int src, int dest) {
    std::vector<int> res;
    std::unordered_map<int, int> dist;
    std::unordered_map<int, int> parent;
    std::queue<int> q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        if (current == dest) {
            while (parent.find(dest) != parent.end()) {
                res.push_back(dest);
                dest = parent[dest];
            }
            res.push_back(src);
            return res;
        }
        for (int neighbour : adj[current]) {
            if (dist.find(neighbour) == dist.end()) {
                dist[neighbour] = dist[current] + 1;
                parent[neighbour] = current;
                q.push(neighbour);
            }
        }
    }
    return res;
}

void adjust_paths(std::vector<int>& path1, std::vector<int>& path2) {
    if (path1[0] == path2[0]) { return; }
    int sz = path1.size();
    if (path1[0] == path2[sz - 1]) { 
        std::reverse(path2.begin(), path2.end()); 
    } else if (path1[sz - 1] == path2[0]) {
        std::reverse(path1.begin(), path1.end());
    } else if (path1[sz - 1] == path2[sz - 1]) {
        std::reverse(path1.begin(), path1.end());
        std::reverse(path2.begin(), path2.end()); 
    }
}

int find_common_id(umiusi& adj, int top, int left, int diagonal) {
    int res{};
    for (int id : adj[top]) {
        if (id == diagonal) { continue; }
        if (adj[left].find(id) != adj[left].end()) {
            res = id;
        }
    }
    return res;
}

std::vector<std::vector<int>> build_grid(umiusi& adj, std::vector<int>& path1, std::vector<int>& path2) {
    adjust_paths(path1, path2);
    int sz = path1.size();
    std::vector<std::vector<int>> grid(sz, std::vector<int>(sz));
    for (int i = 0; i < sz; ++i) {
        grid[0][i] = path1[i];
        grid[i][0] = path2[i];
    }
    for (int i = 1; i < sz; ++i) {
        for (int j = 1; j < sz; ++j) {
            int top = grid[i - 1][j];
            int left = grid[i][j - 1];
            int diagonal = grid[i - 1][j - 1];
            grid[i][j] = find_common_id(adj, top, left, diagonal);       
        }
    }
    return grid;
}