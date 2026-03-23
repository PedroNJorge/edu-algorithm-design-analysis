#include <iostream>
#include <climits>
#include <queue>
#include <vector>

using namespace std;

class Graph {
public:
    vector<pair<pair<int, int>, vector<int>>> v;  // Node: (id, depth), [adj]
};

int main() {
    /*
     * Diametro: Max de excentricidade global
     * Raio: Min de excentricidade global
     * Logo, calcular excentricidade de cada nó e ver max e min
     *
     * Nós centrais: Nós cuja excentricidade = raio
     * Nós perifericos: Nós cuja excentricidade = diametro
     */

    int n;
    cin >> n;

    Graph G;
    G.v.push_back({{-1,-1},{}});

    for (int i = 1; i <= n; i++) { G.v.push_back({{i, 0}, {}}); }

    int E;
    cin >> E;
    for (int i = 0; i < E; i++) {
        int v1, v2;
        cin >> v1 >> v2;

        G.v[v1].second.push_back(v2);
        G.v[v2].second.push_back(v1);
    }

    vector<int> excentricidade(n+1, 0);

    for (int v = 1; v <= n; v++) {
        vector<bool> visited(n+1, false);
        int maxDepth = 0;
        queue<int> frontier;
        frontier.push(v);
        visited[v] = true;

        while (!frontier.empty()) {
            int node = frontier.front();
            frontier.pop();

            for (int i : G.v[node].second) {
                if (!visited[i]) {
                    frontier.push(i);
                    visited[i] = true;
                    G.v[i].first.second = G.v[node].first.second + 1;
                    int curDepth = G.v[i].first.second;
                    if (curDepth > maxDepth) maxDepth = curDepth;
                }
            }
        }
    
        excentricidade[v] = maxDepth;
        for (int j = 1; j <= n; j++) { G.v[j].first.second = 0; }
    }

    // Diametro e Raio
    int d = INT_MIN, r = INT_MAX;
    for (int i = 1; i <= n; i++) {
        if (excentricidade[i] > d) d = excentricidade[i];
        if (excentricidade[i] < r) r = excentricidade[i];
    }

    cout << d << endl;
    cout << r << endl;


    // Nós centrais e perifericos
    vector<int> centrais;
    vector<int> perifericos;
    for (int i = 1; i <= n; i++) {
        if (excentricidade[i] == d) perifericos.push_back(i);
        if (excentricidade[i] == r) centrais.push_back(i);
    }

    for (size_t i = 0; i < centrais.size(); i++) {
        if (i > 0) cout << " ";
        cout << centrais[i];
    }
    cout << endl;

    for (size_t i = 0; i < perifericos.size(); i++) {
        if (i > 0) cout << " ";
        cout << perifericos[i];
    }
    cout << endl;

    return 0;
}
