#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Graph {
    public:
        vector<pair<pair<int, int>, vector<int>>> v;  // ({val, depth}, {adj})
};

int main() {
    int n;
    cin >> n;

    // Weights a_i
    Graph G;
    G.v.push_back({{},{}});
    for (int i = 1; i <= n; i++) {
        int val;
        cin >> val;
        G.v.push_back({{val, 0}, {}});
    }

    // Adj
    int r;
    cin >> r;
    for (int i = 0; i < r; i++) {
        int x, y;
        cin >> x >> y;
        
        G.v[x].second.push_back(y);
        G.v[y].second.push_back(x);
    }

    int start, max_depth;
    cin >> start >> max_depth;

    if (G.v[start].first.first > 0) cout << "Que sorte" << endl;
    else {  // BFS
        int available = 0;

        vector<bool> visited(n+1, false);
        queue<int> frontier;
        frontier.push(start);
        visited[start] = true;

        while (!frontier.empty()) {
            int cur = frontier.front();
            frontier.pop();
            int curDepth = G.v[cur].first.second;

            for (int i : G.v[cur].second) {
                if (!visited[i] && curDepth < max_depth) {
                    visited[i] = true;
                    G.v[i].first.second = curDepth + 1;
                    frontier.push(i);
                    if (G.v[i].first.first > 0) available++;
                }
            }
        }
        cout << available << endl;
    }
    return 0;
}
