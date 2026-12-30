#include <iostream>
#include <queue>
#include <array>
#include <vector>

using namespace std;

class Graph {
public:
    vector<vector<array<int, 2>>> v;  // { adj : {v, d} }
};

int main() {
    int n, a;
    cin >> n >> a;

    Graph g;
    g.v.resize(n + 1);
    vector<int> ES = vector(n + 1, 0);
    vector<int> indeg = vector(n + 1, 0);

    for (int _ = 0; _ < a; _++) {
        int i, j, d;
        cin >> i >> j >> d;
        g.v[i].push_back({j, d});
        indeg[j]++;
    }

    // CPM on AOA
    // forward pass
    queue<int> frontier;
    frontier.push(1);

    vector<int> activityEF;

    while (!frontier.empty()) {
        int u = frontier.front(); frontier.pop();

        for (auto [v, d] : g.v[u]) {
            activityEF.push_back(ES[u] + d);

            indeg[v]--;
            ES[v] = max(ES[v], ES[u] + d);
            if (indeg[v] == 0) frontier.push(v);
        }
    }

    int p;
    cin >> p;
    for (int _ = 0; _ < p; _++) {
        int t; cin >> t;
        cout << t << " ";
        int numDone = 0;

        for (int EF : activityEF) {
            if (EF <= t) numDone++;
        }
        cout << numDone << endl;
    }
    return 0;
}
