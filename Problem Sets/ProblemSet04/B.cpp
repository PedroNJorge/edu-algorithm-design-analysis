#include <iostream>
#include <vector>
#include <array>
#include <set>

using namespace std;

const int INF = 1e9;

class Graph {
public:
    vector<vector<array<int, 2>>> v;  // { adj: {w, v} }
};

int main() {
    int n, s;
    cin >> n >> s;

    Graph g;
    g.v.resize(n + 1);

    int x = 0, y, w;
    while (true) {
        cin >> x;
        if (x == -1) break;
        cin >> y >> w;
        g.v[x].push_back({w, y});
        g.v[y].push_back({w, x});
    }

    // Dijkstra
    set<array<int, 2>> Q;
    vector<int> delta = vector(n + 1, INF);
    vector<bool> inS = vector(n + 1, false);
    delta[s] = 0;
    cout << s;

    for (int i = 1; i <= n; i++) {
        Q.insert({delta[i], i});
    }

    while (!Q.empty()) {
        auto [d, u] = *Q.begin(); Q.erase({d, u});
        if (inS[u] || d == INF) continue;
        inS[u] = true;
        if (u != s) cout << " " << u;


        for (auto [w, v] : g.v[u]) {
            if (delta[u] + w < delta[v]) {
                Q.erase({delta[v], v});
                delta[v] = delta[u] + w;
                Q.insert({delta[v], v});
            }
        }
    }
    cout << endl;
    return 0;
}
