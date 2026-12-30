#include <iostream>
#include <queue>
#include <vector>
#include <stack>

using namespace std;

class Graph {
public:
    vector<vector<int>> v;
};

void dfs(Graph& G, stack<int>& s, vector<bool>& visited, int i) {
    visited[i] = true;
    for (int v : G.v[i]) {
        if (!visited[v]) dfs(G, s, visited, v);
    }
    s.push(i);
}

int main() {
    int casos;
    cin >> casos;

    for (int caso = 1; caso <= casos; caso++) {
        cout << "Caso #" << caso << endl;
        int n;
        cin >> n;

        Graph G;
        Graph G_T;  // transpose
        for (int i = 0; i <= n; i++) {
            G.v.push_back({});
            G_T.v.push_back({});
        }

        for (int i = 0; i < n; i++) {
            int v, k;
            cin >> v >> k;

            for (int j = 0; j < k; j++) {
                int x;
                cin >> x;
                G.v[v].push_back(x);
                G_T.v[x].push_back(v);
            }
        }

        // Find SCC using Kosaraju-Sharir Algorithm
        // Stack build
        stack<int> s;
        vector<bool> visited(n+1, false);
        for (int i = 1; i <= n; i++) {
            if (!visited[i]) dfs(G, s, visited, i);
        }

        // Travel G^T
        vector<int> scc_sizes;
        visited.assign(n+1, false);
        while (!s.empty()) {
            int node = s.top();
            s.pop();
            int sccSize = 1;
            if (visited[node]) continue;

            // BFS
            queue<int> frontier;
            frontier.push(node);
            visited[node] = true;
            while (!frontier.empty()) {
                int i = frontier.front();
                frontier.pop();

                for (int v : G_T.v[i]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        sccSize++;
                        frontier.push(v);
                    }
                }
            }
            scc_sizes.push_back(sccSize);
        }

        // Count scc with size >= 4
        int bigGroups = 0, remaining = 0;
        for (int i : scc_sizes) {
            if (i >= 4) bigGroups++;
            else remaining += i;
        }
        cout << bigGroups << " " << remaining << endl;
    }
    return 0;
}
