#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <queue>

typedef std::unordered_map<int, std::vector<int>> umivi;

void read_line(const std::string&, umivi&);
std::vector<int> bfs(umivi&, int, int);


int main() {
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        umivi adj;
        for (std::string temp; file >> temp; ) {
            read_line(temp, adj);
        }
        std::vector<int> edges;
        for (const auto& a : adj) {
            if (a.second.size() == 2) {
                edges.push_back(a.first);
            }
        }
        int res{};
        auto path1 = bfs(adj, edges[0], edges[1]);
        auto path2 = bfs(adj, edges[0], edges[2]);
        if (path1.size() == path2.size()) {
            int pos = path1.size() / 2;
            auto path3 = bfs(adj, edges[1], edges[3]);
            res = bfs(adj, path3[pos], path2[pos])[pos];
        } else if (path1.size() < path2.size()) {
            int pos = path1.size() / 2;
            auto path3 = bfs(adj, edges[2], edges[3]);
            res = bfs(adj, path1[pos], path3[pos])[pos];
        }
        else {
            int pos = path2.size() / 2;
            auto path3 = bfs(adj, edges[1], edges[3]);
            res = bfs(adj, path3[pos], path2[pos])[pos];
        }
        std::cout << res << " @djngalja\n";
    }
    return 0;
}


void read_line(const std::string& str, umivi& adj) {
    std::string temp;
    int key{};
    for (char ch : str) {
        if (ch == '-') {
            key = std::stoi(temp);
            temp.clear();
            continue;
        } else if (ch == ',') {
            int val = std::stoi(temp);
            adj[key].push_back(val);
            adj[val].push_back(key);
            temp.clear();
            continue; 
        }
        temp += ch;
    }
    int val = std::stoi(temp);
    adj[key].push_back(val);
    adj[val].push_back(key);
}

std::vector<int> bfs(umivi& adj, int src, int dest) {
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