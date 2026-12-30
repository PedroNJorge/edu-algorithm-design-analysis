#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Graph {
public:
    vector<vector<int>> v;
};

int main() {
    int n, r;
    cin >> n >> r;

    Graph G;
    for (int i = 0; i <= n; i++) { G.v.push_back({}); }

    for (int i = 0; i < r; i++) {
        int x, y;
        cin >> x >> y;

        G.v[x].push_back(y);
        G.v[y].push_back(x);
    }

    // Calculate components
    vector<int> component(n+1, 0);
    vector<bool> visited(n+1, false);
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            queue<int> frontier;
            frontier.push(i);
            visited[i] = true;

            int maxId = i;
            vector<int> seenNodes;
            seenNodes.push_back(i);
            while (!frontier.empty()) {
                int node = frontier.front();
                frontier.pop();

                for (int v : G.v[node]) {
                    if (!visited[v]) {
                        if (v > maxId) maxId = v;
                        visited[v] = true;
                        frontier.push(v);
                        seenNodes.push_back(v);
                    }
                }
            }
            for (int j : seenNodes) { component[j] = maxId; }
        }
    }

    int q;
    cin >> q;

    for (int i = 0; i < q; i++) {
        int x;
        cin >> x;
        printf("No %d: %d\n", x, component[x]);
    }
    return 0;
}
