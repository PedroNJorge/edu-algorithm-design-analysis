#include <iostream>
#include <climits>
#include <vector>
#include <string>
#include <queue>

using namespace std;

vector<pair<int, int>> DIR = {
    {0, 1},
    {0, -1},
    {1, 0},
    {-1, 0}
};

int main() {
    int l, c;
    cin >> l >> c;

    vector<string> grid;
    vector<vector<int>> distance(l, vector<int>(c, -1)); // -1 == Not Visited
    vector<pair<int, int>> cellsA;

    queue<pair<int, int>> frontier;
    for (int i = 0; i < l; i++) {
        string s;
        cin >> s;
        grid.push_back(s);
        for (int j = 0; j < c; j++) {
            char car = grid[i][j];
            if (car == '#') {
                distance[i][j] = 0;
                frontier.push({i, j});
            } else if (car == 'A') cellsA.push_back({i, j});
        }
    }

    // Multi-source BFS
    while (!frontier.empty()) {
        auto [i, j] = frontier.front();
        frontier.pop();
        int curDepth = distance[i][j];

        for (auto [di, dj] : DIR) {
            int ni = i + di;
            int nj = j + dj;
            if (ni >= 0 && ni < l && nj >= 0 && nj < c && distance[ni][nj] == -1) {
                distance[ni][nj] = curDepth + 1;
                frontier.push({ni, nj});
            }
        }
    }

    // Calculate N_min and N_max
    int nMin = INT_MAX, nMax = INT_MIN;
    for (auto [i, j] : cellsA) {
        int numDays = distance[i][j];
        if (numDays < nMin) nMin = numDays;
        if (numDays > nMax) nMax = numDays;
    }
    printf("%d %d\n", nMin, nMax);
    return 0;
}
