#include <iostream>
#include <vector>
#include <string>

using namespace std;

int l, c;
vector<pair<int, int>> DIR = {
    {0, 1},
    {1, 0},
    {0, -1},
    {-1, 0},
    {1, 1},
    {1, -1},
    {-1, 1},
    {-1, -1}
};

int dfs(vector<string>& grid, int i, int j) {
    if (i < 0 || i >= l || j < 0 || j >= c || grid[i][j] != '#') return 0;

    grid[i][j] = 'V';  // Visited
    int size = 1;
    for (auto [di, dj] : DIR) {
        size += dfs(grid, i + di, j + dj);
    }
    return size;
}

int main() {
    int casos;
    cin >> casos;

    for (int _ = 0; _ < casos; _++) {
        cin >> l >> c;

        vector<string> grid;
        for (int i = 0; i < l; i++) {
            string s;
            cin >> s;
            grid.push_back(s);
        }

        int maxCells = 0;
        for (int i = 0; i < l; i++) {
            for (int j = 0; j < c; j++) {
                if (grid[i][j] == '#') {
                    int curSize = dfs(grid, i, j);
                    if (curSize > maxCells) maxCells = curSize;
                }
            }
        }
        cout << maxCells << endl;
    }
    return 0;
}
