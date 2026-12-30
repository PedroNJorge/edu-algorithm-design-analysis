#include <iostream>
#include <array>
#include <vector>
#include <set>

using namespace std;
const int INF = 1e9;

class Graph {
public:
    vector<vector<array<int, 3>>> v;  // { adj : {v, d, p} }
};

int main() {
    int k, s, m;
    cin >> k >> s >> m;
    int n, r;
    cin >> n >> r;

    Graph g; g.v.resize(n + 1);
    for (int _ = 0; _ < r; _++) {
        int x, y, d, p;
        cin >> x >> y >> d >> p;
        if (d >= k) g.v[x].push_back({y, d, p});
    }

    // Dijkstra
    // key -> minimum cost per ticket (sum of p's) from s -> u
    // Q -> minHeap
    // V = Q U S
    set<array<int, 2>> Q;  // (key, v)
    vector<bool> inS = vector(n + 1, false);
    vector<int> key = vector(n + 1, INF);
    vector<int> seats = vector(n + 1, -INF);
    seats[s] = INF; key[s] = 0;
    for (int i = 1; i <= n; i++) { Q.insert({key[i], i}); }

    while (!Q.empty()) {
        auto [curK, u] = *Q.begin(); Q.erase(Q.begin());
        if (curK == INF || inS[u]) continue;
        inS[u] = true;
        
        // RELAX EDGES
        for (auto [v, d, p] : g.v[u]) {
            if (curK + p < key[v]) {  // better cost
                Q.erase({key[v], v});
                key[v] = curK + p; seats[v] = min(seats[u], d);
                Q.insert({key[v], v});
            } else if (curK + p == key[v]) {  // check better seats
                if (seats[v] < min(seats[u], d)) seats[v] = min(seats[u], d);
            }
        }
    }

    // All destinations
    bool anyPossible = false;
    for (int i = 1; i <= n; i++) {
        if (i == s) continue;
        if (key[i] <= m && seats[i] >= k) {
            anyPossible = true;
            cout << "Destino " << i << ": " << key[i] << endl;
        }
    }
    if (!anyPossible) cout << "Impossivel" << endl;
    return 0;
}
