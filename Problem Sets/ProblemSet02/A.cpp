#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Graph {
public:
    vector<pair<int, vector<int>>> v;
};

bool all_visited(vector<bool> v) {
    int n = v.size();
    for (int i = 1; i <= n; i++) {
        if (!v[i]) return false;
    }
    return true;
}

int main() {
    /*
     * Obj: Contar num de partes conexas do grafo.
     *      Usar BFS a partir de um nó v e fazer o array de pai[*]
     */

    int N, L;
    cin >> N >> L;

    // Create Graph
    Graph G;
    G.v.push_back({-1,{}});

    for (int i = 1; i <= N; i++) {
        G.v.push_back({i, {}});
    }

    // Read connections
    for (int i = 0; i < L; i++) {
        int v1, v2;
        cin >> v1 >> v2;

        G.v[v1].second.push_back(v2);
        G.v[v2].second.push_back(v1);
    }

    vector<bool> visited(N+1, false);

    int components = 0;

    for (int start = 1; start <= N; start++) {
        if (!visited[start]) {
            components++;

            queue<int> frontier;
            frontier.push(start);
            visited[start] = true;
            while (!frontier.empty()) {
                int v = frontier.front();
                frontier.pop();

                for (int node : G.v[v].second) {
                    if (!visited[node]) {
                        frontier.push(node);
                        visited[node] = true;
                    }
                }
            }
        }
    }
    cout << components << endl;
    return 0;
}
