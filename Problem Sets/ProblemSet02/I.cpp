#include <iostream>
#include <unordered_set>
#include <queue>
#include <string>
#include <vector>

using namespace std;

const int SIZE = 8;
const char ACTIONS[3] = {'A', 'B', 'C'};

class Node {
public:
    char action;
    int parentIdx;
    int depth;
    vector<int> config;

    Node(char a, int p, int d, vector<int> c)
        : action(a), parentIdx(p), depth(d), config(c) {};
};

string myHash(const vector<int>& config) {
    string s;
    for (int i : config) { s += i + '0'; }
    return s;
}

vector<int> applyAction(vector<int> curConfig, char action) {
    switch (action) {
        case 'A':
            // swap
            for (int i = 0; i < SIZE/2; i++) {
                int goTo = i + SIZE/2;
                int temp = curConfig[goTo];

                curConfig[goTo] = curConfig[i];
                curConfig[i] = temp;
            }
            break;

        case 'B': {
            // shift rows
            int last1 = curConfig[SIZE/2 - 1];
            int last2 = curConfig[SIZE - 1];
            for (int i = SIZE/2 - 1; i > 0; i--) {
               curConfig[i] = curConfig[i-1];
               curConfig[i + SIZE/2] = curConfig[i-1 + SIZE/2];
            }
            curConfig[0] = last1;
            curConfig[SIZE/2] = last2;
            break;
                  }

        case 'C': {
            // shift square
            int temp = curConfig[5];
            curConfig[5] = curConfig[6];
            curConfig[6] = curConfig[2];
            curConfig[2] = curConfig[1];
            curConfig[1] = temp;
            break;
                  }

        default:
            break;
    }

    return curConfig;
}


int main() {
    string obj;
    for (int i = 0; i < SIZE / 2; i++) {
        int j;
        cin >> j;
        obj += j + '0';
    }
    string last4 = "";
    for (int i = 0; i < SIZE / 2; i++) {
        int j;
        cin >> j;
        last4 = (char)(j + '0') + last4;
    }
    obj += last4;

    vector<Node> nodes;
    nodes.push_back(Node('.', -1, 0, {1, 2, 3, 4, 8, 7, 6, 5}));

    queue<int> frontier;
    frontier.push(0);

    unordered_set<string> visited;
    visited.insert(myHash(nodes[0].config));

    int solutionIdx = -1;
    while (!frontier.empty()) {
        int i = frontier.front();
        frontier.pop();

        if (myHash(nodes[i].config) == obj) {
            solutionIdx = i;
            break;
        }

        int curDepth = nodes[i].depth;
        for (char a : ACTIONS) {
            auto newConfig = applyAction(nodes[i].config, a);
            string key = myHash(newConfig);

            if (visited.find(key) != visited.end()) continue;

            nodes.push_back(Node(a, i, curDepth+1, newConfig));
            frontier.push(nodes.size() - 1);
            visited.insert(key);
        }
    }

    if (solutionIdx != -1) {
        int solLenght = nodes[solutionIdx].depth;
        int curIdx = solutionIdx;
        string actions = "";
        while (curIdx != -1) {
            char a = nodes[curIdx].action;
            if (a != '.') actions = a + actions;
            curIdx = nodes[curIdx].parentIdx;
        }

        cout << solLenght << endl;
        cout << actions << endl;
    }
    return 0;
}
