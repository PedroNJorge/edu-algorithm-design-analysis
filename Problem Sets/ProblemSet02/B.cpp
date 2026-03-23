#include <iostream>
#include <queue>
#include <vector>

using namespace std;

class Node {
public:
    int value;
    vector<int> adj;
    bool visited;
    int id;

    Node(int v, int id) : value(v), adj({}), visited(false), id(id) {}
};

class Graph {
public:
    vector<Node> v;
};

int main() {
    int n;
    cin >> n;

    Graph G;
    G.v.push_back(Node(-1,-1));
    for (int i = 1; i <= n; i++) {
        int a_i;
        cin >> a_i;
        G.v.push_back(Node(a_i, i));
    }

    int r;
    cin >> r;
    for (int i = 0; i < r; i++) {
        int x, y;
        cin >> x >> y;

        G.v[x].adj.push_back(y);
        G.v[y].adj.push_back(x);
    }

    int k;
    cin >> k;
    for (int _ = 0; _ < k; _++) {
        int start;
        cin >> start;
        Node& node = G.v[start];

        if (node.value != 0) cout << start << endl;
        else {
            Node* maxVal = &node;
            queue<int> frontier;
            frontier.push(start);
            node.visited = true;
            
            while (!frontier.empty()) {
                int v = frontier.front();
                frontier.pop();
                Node& cur = G.v[v];
                if (cur.value > maxVal->value ||
                        (cur.value == maxVal->value && cur.id < maxVal->id))
                    maxVal = &cur; 

                for (int id : cur.adj) {
                    Node& n = G.v[id];
                    if (!n.visited) {
                        frontier.push(n.id);
                        n.visited = true;
                    }
                }
            }

            for (int i = 1; i <= n; i++) { G.v[i].visited = false; }

            if (maxVal->value == 0) cout << "Impossivel" << endl;
            else cout << maxVal->id << endl;
        }
    }
    return 0;
}
