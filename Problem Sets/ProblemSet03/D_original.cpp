#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Graph {
public:
    vector<pair<vector<int>, vector<pair<int, int>>>> v; // {{Grau_E, ES, pai}, {adj, d_ij}}
};

int main() {
    int N, A, K;
    cin >> N >> A >> K;

    Graph g;
    for (int i = 0; i <= N; i++) { g.v.push_back({{0, 0, -1}, {}}); }

    for (int e = 0; e < A; e++) {
        int i, j, d;
        cin >> i >> j >> d;
        g.v[i].second.push_back({j, d});
        g.v[j].first[0]++;
    }

    // Establish S
    queue<int> s;
    for (int i = 1; i <= N; i++) {
        if (g.v[i].first[0] == 0) {
            s.push(i);
            break;
        }
    }

    while (!s.empty()) {
        int i = s.front();
        s.pop();

        int paiES = g.v[i].first[1];
        for (auto [v, d] : g.v[i].second) {
            g.v[v].first[0]--;
            if (g.v[v].first[0] == 0) s.push(v);
            int newES = paiES + d;
            if (v == K) cout << newES << endl;
            if (g.v[v].first[1] < newES) {
                g.v[v].first[1] = newES;
                if (v == K) cout << g.v[v].first[1] << endl;
                g.v[v].first[2] = i;
            }
        }
    }

    int atividadesRealizadas = 0;
    for (int i = 1; i <= N; i++) {
        if (i != K && g.v[i].first[1] < g.v[K].first[1])
            atividadesRealizadas++;
    }

    int resto = A - atividadesRealizadas;
    cout << resto << endl;
    return 0;
}
