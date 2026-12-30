#include <iostream>
#include <climits>
#include <vector>
#include <queue>

using namespace std;

class Graph {
public:
    vector<vector<vector<int>>> v;  // { adj: {d, p, v} }
                                    // d = lugares disponiveis
                                    // p = preco por pessoa
};

int main() {
    int k, s, m;
    cin >> k >> s >> m;

    Graph g;
    int n, r;
    cin >> n >> r;
    g.v.resize(n + 1);

    for (int i = 0; i < r; i++) {
        int x, y, d, p;
        cin >> x >> y >> d >> p;
        if (d >= k) g.v[x].push_back({d, p, y});
    }

    // Dijkstra
    // min heap
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> Q;
    /*
    for (int i = 1; i <= n; i++) {
        if (i == s) Q.push({0, i});
        else Q.push({INT_MAX, i});
    }
    */
    Q.push({0, s});

    // S
    vector<bool> inS = vector(n + 1, false);
    vector<int> parent = vector(n + 1, -1);
    vector<int> delta = vector(n + 1, INT_MAX);  // key
    vector<int> seats = vector(n + 1, -1);
    delta[s] = 0;
    seats[s] = INT_MAX;

    while (!Q.empty()) {
        auto [d, u] = Q.top();
        Q.pop();

        if (inS[u]) continue;
        inS[u] = true;

        // RELAX EDGES
        for (vector<int> adj : g.v[u]) {
            int d = adj[0], p = adj[1], v = adj[2];
            if (delta[u] + p < delta[v]) {
                delta[v] = delta[u] + p;
                parent[v] = u;
                seats[v] = min(seats[u], d);
                Q.push({delta[v], v });
            }
        }
    }


    // Find possible
    bool isPossible = false;
    for (int i = 1; i <= n; i++) {
        if (i == s) continue;
        if (seats[i] >= k && delta[i] <= m) {
            isPossible = true;
            cout << "Destino " << i << ": " << delta[i] << endl;
        }
    }

    if (!isPossible) cout << "Impossivel" << endl;
    return 0;
}
