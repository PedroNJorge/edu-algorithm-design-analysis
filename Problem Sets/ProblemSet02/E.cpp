#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Graph {
public:
    vector<pair<int, vector<int>>> v;  // (Grau_E, {adj})
};

int main() {
    /*
     * Topological order: Use Khan's Algorithm
     */
    int n, m;
    cin >> n >> m;

    Graph G;
    G.v.push_back({-1, {}});

    for (int i = 1; i <= n; i++) { G.v.push_back({0, {}}); }
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        G.v[a].second.push_back(b);
        G.v[b].first++;
    }

    queue<int> can_expand;
    vector<int> order;

    for (int i = 1; i <= n; i++) {
        if (G.v[i].first == 0) can_expand.push(i);
    }

    while (!can_expand.empty()) {
        int node = can_expand.front();
        can_expand.pop();

        order.push_back(node);
        for (int i : G.v[node].second) {
            G.v[i].first--;
            if (G.v[i].first == 0) can_expand.push(i);
        }
    }

    if (order.size() != (size_t)n) cout << "IMPOSSIBLE" << endl;
    else {
        for (int i = 0; i < n; i++) {
            if (i > 0) cout << " ";
            cout << order[i];
        }
        cout << endl;
    }

    return 0;
}
