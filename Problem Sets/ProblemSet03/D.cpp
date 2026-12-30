#include <iostream>
#include <vector>
#include <array>
#include <set>
#include <algorithm>

using namespace std;

class Graph {
public:
    vector<vector<array<int, 2>>> v;  // { adj : {v, d} }
};

int main() {
    int n, a, k;
    cin >> n >> a >> k;

    Graph g; g.v.resize(n + 1);
    for (int i = 1; i <= n; i++) { g.v[i].resize(n + 1); }
    vector<int> indeg = vector(n + 1, 0);
    vector<int> ES = vector(n + 1, 0);
    for (int _ = 0; _ < a; _++) {
        int i, j, d;
        cin >> i >> j >> d;
        g.v[i].push_back({j, d});
        indeg[j]++;
    }

    // AOA CPM - forward pass only
    int totalDuration = 0, toDo = a;
    vector<array<int, 2>> A;
    set<int> frontier;
    frontier.insert(1);
    while (!frontier.empty()) {
        int u = *frontier.begin(); frontier.erase(frontier.begin());
        for (auto [v, d] : g.v[u]) {
            toDo--;
            totalDuration += d;
            A.push_back({ES[u], ES[u] + d});
            indeg[v]--;
            ES[v] = max(ES[v], ES[u] + d);
            if (indeg[v] == 0) {
                if (v == k) break;
                frontier.insert(v);
            }
        }
    }
    cout << toDo << " " << totalDuration << endl;
    return 0;
}
