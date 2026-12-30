#include <iostream>
#include <array>
#include <vector>
#include <set>

const int INF = 1e9;

using namespace std;

class Graph {
public:
    vector<vector<array<int, 2>>> v;  // { adj : {d, v} }
};

int main() {
    int k, s, m;
    cin >> k >> s >> m;
    int n, r;
    cin >> n >> r;

    Graph g;
    g.v.resize(n + 1);
    for (int i = 0; i < r; i++) {
        int x, y, d;
        cin >> x >> y >> d;

        g.v[x].push_back({d, y});
    }

    // Dijkstra
    // max PQ
    set<array<int, 2>, greater<array<int, 2>>> Q;
    vector<bool> inS = vector(n + 1, false);
    vector<int> delta = vector(n + 1, -INF);
    delta[s] = m;

    for (int i = 1; i <= n; i++) {
        Q.insert({delta[i], i});
    }

    while (!Q.empty()) {
        auto [d, u] = *Q.begin(); Q.erase(Q.begin());
        if (inS[u]) continue;

        for (auto [w, v] : g.v[u]) {
            if (min(d, w) > delta[v]) {
                Q.erase({delta[v], v});
                delta[v] = min(d, w);
                Q.insert({delta[v], v});
            }
        }
    }

    bool found = false;
    for (int i = 1; i <= n; i++) {
        if (i == s) continue;
        if (delta[i] >= k && delta[i] <= m) {
            cout << "Destino " << i << ": " << delta[i] << endl;
            found = true;
        }
    }
    if (!found) cout << "Impossivel" << endl;

    return 0;
}
