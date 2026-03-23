#include <cstdio>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int m;
    scanf("%d", &m);

    int f[m];
    for (int i = 0; i < m; i++) { scanf("%d", &f[i]); }

    int t;
    scanf("%d", &t);

    int num_lazy = 0;
    vector<int> visited;

    int MAX = 100000;
    int j = 0;
    while (j < MAX) {
        // Check for cycles
        auto it = find(visited.begin(), visited.end(), t);
        if (it != visited.end()) {
            cout << "INCOMPETENTE" << endl;
            return 0;
        }
        visited.push_back(t);

        if (f[t] < 0 || f[t] >= m) {
            cout << "POLICIA" << endl;
            return 0;
        } else if (t != f[t]) {
            t = f[t];
            num_lazy++;
        } else break;

        j++;
    }
    
    if (j == MAX) cout << "MAX REACHED" << endl;

    cout << num_lazy << endl;
    return 0;
}
