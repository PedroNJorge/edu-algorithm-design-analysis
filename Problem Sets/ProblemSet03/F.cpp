#include <iostream>
#include <map>
#include <vector>
#include <queue>
#include <array>

using namespace std;

typedef struct Activity {
    int ES;
    int EF;
} Activity;

class Graph {
public:
    vector<vector<array<int, 2>>> v;  // { adj : {v, d} }        
};

int main() {
    int n, a;
    cin >> n >> a;

    vector<int> indeg = vector(n + 1, 0);
    
    Graph g; g.v.resize(n + 1);
    for (int _ = 0; _ < a; _++) {
        int i, j, d;
        cin >> i >> j >> d;
        g.v[i].push_back({j, d});
        indeg[j]++;
    }
    vector<int> ES = vector(n + 1, 0);

    vector<Activity> activities;

    // AOA CPM
    // forward pass
    queue<int> frontier; frontier.push(1);
    while (!frontier.empty()) {
        int u = frontier.front(); frontier.pop();
        for (auto [v, d] : g.v[u]) {
            indeg[v]--;
            if (indeg[v] == 0) frontier.push(v);
            Activity a; a.ES = ES[u]; a.EF = a.ES + d;
            activities.push_back(a);
            ES[v] = max(ES[v], a.EF);
        }
    }

    map<int, int> deltaMap;  // time -> net change in active activities
    for (Activity a : activities) {
        deltaMap[a.ES] += 1;
        deltaMap[a.EF] -= 1;
    }

    int curActivities = 0;
    int instant = 0;
    int maxSimul = 0;
    for (auto [time, delta] : deltaMap) {
        curActivities += delta;
        if (curActivities > maxSimul) {
            maxSimul = curActivities;
            instant = time;
        }
    }

    cout << ES[n] << " " << maxSimul << " " << instant << endl;
    return 0;
}
