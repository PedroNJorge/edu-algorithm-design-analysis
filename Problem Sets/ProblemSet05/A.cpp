#include <iostream>
#include <vector>
#include <array>
#include <queue>

const int INF = 1e9;

using namespace std;

class Graph {
public:
    vector<vector<array<int, 3>>> v;  // { adj : {v, c, f} }
};

int hasEdge(Graph g, int u, int v) {
    // Check if has edge (u, v)
    int i = 0;
    for (auto [x, cap, flow] : g.v[u]) {
        if (x == v) return i;
        i++;
    }
    return -1;
}

pair<vector<int>, int> findAugmentingPath(Graph residual, int n, int s, int t) {
    // BFS for augmenting path p: Edmond-Karp
    queue<int> frontier;
    vector<bool> visited = vector(n + 1, false);
    vector<int> parent = vector(n + 1, -1);
    frontier.push(s);
    int c_fp = INF;

    while (!frontier.empty()) {
        int u = frontier.front();
        frontier.pop();

        for (auto [v, c, _] : residual.v[u]) {
            if (!visited[v]) {
                visited[v] = true;
                c_fp = min(c_fp, c);
                parent[v] = u;
                if (v == t) break;
                frontier.push(v);
            }
        }
    }
    return pair<vector<int>, int>{parent, c_fp};
}

int main() {
    int n, r;
    cin >> n >> r;
    int s = 1, t = n;

    Graph g;
    g.v.resize(n + r + 1);

    Graph residual;
    residual.v.resize(n + r + 1);

    for (int i = 0; i < r; i++) {
        int a, b;
        cin >> a >> b;
        // a -> x -> b -> a
        int x = ++n;
        g.v[a].push_back({x, 1, 0});
        g.v[x].push_back({b, 1, 0});
        g.v[b].push_back({a, 1, 0});

        residual.v[a].push_back({x, 1, -1});
        residual.v[x].push_back({a, 0, -1});
        residual.v[x].push_back({b, 1, -1});
        residual.v[b].push_back({x, 0, -1});
        residual.v[b].push_back({a, 1, -1});
        residual.v[a].push_back({b, 0, -1});
    }

    auto [parent, c_fp] = findAugmentingPath(residual, n, s, t);
    while (parent[t] != -1) {
        int u = parent[t];
        int v = t;
        while (u != -1) {
            // edge (u, v)
            int idx = hasEdge(g, u, v);
            if (idx != -1) g.v[u][idx][2] += c_fp;
            else g.v[u][hasEdge(g, v, u)][2] += c_fp;

            v = u;
            u = parent[v];
        }

        auto [parent, c_fp] = findAugmentingPath(residual, n, s, t);
    }

    // find value of flow
    int value = 0;
    for (auto [u, c, f] : g.v[s]) { value += f; }
    for (int i = 1; i <= n; i++) { value -= g.v[i][hasEdge(g, i, s)][2]; }
    cout << value << endl;
    return 0;
}
