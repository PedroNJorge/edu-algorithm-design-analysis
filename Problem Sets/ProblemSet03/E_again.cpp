#include <iostream>
#include <vector>
#include <array>
#include <set>

using namespace std;

class Graph {
    public:
        vector<vector<array<int, 2>>> v; 
};

int main() {
    int n, a;
    cin >> n >> a;

    vector<int> indeg = vector(n + 1, 0);
    Graph g; g.v.resize(n + 1);
    for (int _ = 0; _ < a; _++) {
        int i, j, d;
        indeg[j]++;
        g.v[i].push_back({j, d});
    }

    vector<int> ES = vector(n + 1, 0);

    set<int> Q;
    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0) Q.insert(i);
    }

    while (!Q.empty()) {
        int u = *Q.begin(); Q.erase(Q.begin());

        for (auto [v, d] : g.v[u]) {

        }
    }

    return 0;
}
