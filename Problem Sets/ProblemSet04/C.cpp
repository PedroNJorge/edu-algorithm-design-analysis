#include <iostream>
#include <climits>
#include <queue>
#include <vector>

using namespace std;

class Graph {
public:
    vector<vector<pair<int, int>>> v; // { (adj, w) }
};

int main() {
    int n, p, mc;
    cin >> n >> p >> mc;

    Graph g;
    for (int i = 0; i <= n; i++) {g.v.push_back({});}

    for (int i = 0; i < p; i++) {
        int x, y, w;
        cin >> x >> y >> w;

        g.v[x].push_back({y, w});
        g.v[y].push_back({x, w});
    }

    priority_queue<pair<int, int>> maxQ;  // (key, nodeId)

    vector<bool> inMST(n+1, false);
    vector<int> key(n+1, INT_MIN);

    maxQ.push({0, 1});
    key[1] = 0;
    for (int i = 2; i <= n; i++) {
        maxQ.push({INT_MIN, i});
    }

    int r = 0;
    int nodesUsed = 0;
    while (!maxQ.empty()) {
        auto [curKey, u] = maxQ.top();
        maxQ.pop();

        if (key[u] < 0 || inMST[u]) continue;

        inMST[u] = true;
        nodesUsed++;
        r += curKey;

        for (auto [v, w] : g.v[u]) {
            if (!inMST[v] && w > key[v]) {
                key[v] = w;
                maxQ.push({w, v});
            }
        }
    }

    if (nodesUsed != n)
        cout << "impossivel" << endl;
    else {
        int opt = r - mc * (n - 1);
        cout << "rendimento optimo: " << opt << endl;
    }
    return 0;
}
