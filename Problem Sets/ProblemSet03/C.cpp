#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Graph {
public:
    vector<pair<string, vector<int>>> v;  // {color, adj}
};

bool dfs_has_cycle(Graph& G, int i) {
    G.v[i].first = "GRAY";

    for (int v : G.v[i].second) {
        if (G.v[v].first == "GRAY" ||
            (G.v[v].first == "WHITE" && dfs_has_cycle(G, v)))
            return true;
    }
    G.v[i].first = "BLACK";
    return false;
}

int main() {
    cout << boolalpha;
    int num_graphs;
    cin >> num_graphs;

    for (int _ = 1; _ <= num_graphs; _++) {
        int n, r;
        cin >> n >> r;
        Graph G;
        for (int i = 0; i <= n; i++) { G.v.push_back({"WHITE", {}}); }

        for (int i = 0; i < r; i++) {
            int x, y;
            cin >> x >> y;
            G.v[x].second.push_back(y);
        }

        bool hasCycle = false;
        for (int i = 1; i <= n; i++) {
            if (G.v[i].first == "WHITE") hasCycle |= dfs_has_cycle(G, i);
            if (hasCycle) break;
        }
        cout << "Graph #" << _ << ": hasCycle() = " << hasCycle << endl;
    }

    return 0;
}
