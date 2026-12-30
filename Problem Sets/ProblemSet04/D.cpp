#include <iostream>
#include <set>
#include <vector>
#include <array>
#include <algorithm>

const int INF = 1e9;

using namespace std;

class Graph {
public:
    vector<vector<array<int, 3>>> v;  // { adj : {v, altura max, largura min} }
};

int main() {
    int s, a, b;
    /*
    2 ≤ N ≤ 20 000	 	número de nós
    1 ≤ R ≤ 50 000	 	número de ramos (ligações)
    1 ≤ S ≤ N	 	nó origem
    1 ≤ A ≤ B ≤ 50	 	limites inferior e superior para a medida do lado dos contentores (cubos)
    */
    cin >> s >> a >> b;
    int n, r;
    cin >> n >> r;

    Graph g;
    g.v.resize(n + 1);
    for (int i = 0; i < r; i++) {
        int x, y;
        cin >> x >> y;
        g.v[x].push_back({y, -1, -1});
        g.v[y].push_back({x, -1, -1});
    }

    int c;
    cin >> c;
    for (int i = 0; i < c; i++) {
        int x, y, a, l;
        cin >> x >> y >> a >> l;
        auto it = find(g.v[x].begin(), g.v[x].end(), array<int, 3>{y, -1, -1});
        *it = {y, a, l};
    }

    // Dijkstra
    set<array<int, 2>> Q;
    vector<bool> inS = vector(n + 1, false);
    vector<int> key = vector(n + 1, -INF);
    key[s] = INF;

    for (int i = 1; i <= n; i++) {
        Q.insert({key[i], i});
    }

    while (!Q.empty()) {
        auto [k, u] = *Q.begin(); Q.erase(Q.begin());
        if (inS[u]) continue;
        inS[u] = true;

        for (auto [v, a, l] : g.v[u]) {
            if (min(k, min(a, l)) > key[v]) {
                Q.erase({key[v], v});
                key[v] = min(k, min(a, l));
                Q.insert({key[v], v});
            }
        }
    }

    bool flag = false;
    for (int i = 1; i <= n; i++) {
        if (i == s) continue;
        cout << "No " << i << ": " << key[i] << endl;
    }

    return 0;
}
