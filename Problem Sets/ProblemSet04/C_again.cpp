#include <iostream>
#include <array>
#include <vector>
#include <set>

const int INF = 1e9;

using namespace std;

class Graph {
public:
    vector<vector<array<int, 2>>> v;  // { adj : {v, w} }
};

int main() {
    int n, r, m;
    cin >> n >> r >> m;
    
    Graph g; g.v.resize(n + 1);
    for (int _ = 0; _ < r; _++) {
        int x, y, w;
        cin >> x >> y >> w;
        g.v[x].push_back({y, w});
        g.v[y].push_back({x, w});
    }

    // MaxST
    vector<bool> inMST = vector(n + 1, false);
    // key[u] -> max weight of an edge that connects u to the MST
    vector<int> key = vector(n + 1, -INF);
    key[1] = 0;
    set<array<int, 2>, greater<array<int, 2>>> Q;  // (key, v)
    
    // INIT Q:
    for (int i = 1; i <= n; i++) { Q.insert({key[i], i}); } 

    int totalW = 0;    
    bool possible = true;
    while (!Q.empty() && possible) {
        auto [k, u] = *Q.begin(); Q.erase(Q.begin());
        if (inMST[u]) continue;
        if (k == -INF) {
            possible = false;
            break;
        }
        inMST[u] = true;
        totalW += k;
        for (auto [v, w] : g.v[u]) {
            if (!inMST[v] && w > key[v]) {
                Q.erase({key[v], v});
                key[v] = w;
                Q.insert({key[v], v});
            }
        }
    }

    if (!possible) cout << "impossivel" << endl;
    else cout << "rendimento optimo: " << totalW - (n - 1)*m << endl;

    return 0;
}
