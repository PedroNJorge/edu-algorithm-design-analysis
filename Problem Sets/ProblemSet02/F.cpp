#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <map>

using namespace std;

class Graph {
public:
    vector<pair<int, vector<int>>> v;  // (Grau_E, {})
};

int main() {
    // Khan's Algorithm
    int N;
    cin >> N;
    vector<string> words;

    map<char, int> letter_order;
    map<int, char> inverse_order;
    Graph G;
    int letters_seen = 0;
    for (int i = 0; i < N; i++) {
        string s;
        cin >> s;
        words.push_back(s);

        for (char c : s) {
            auto it = letter_order.find(c);
            if (it == letter_order.end()) {
                letter_order[c] = letters_seen;
                inverse_order[letters_seen] = c;
                G.v.push_back({0, {}});
                letters_seen++;
            }
        }
    }

    // Only need to compare words w_i and w_i+1 to check topological order
    for (int i = 1; i < N; i++) {
        string w1 = words[i-1], w2 = words[i];
        int n = min(w1.length(), w2.length());
        int j = 0;
        while (j < n) {
            char c1 = w1[j], c2 = w2[j];
            int orderC1 = letter_order[c1], orderC2 = letter_order[c2];
            if (c1 != c2) {  // c1 preceds c2
                G.v[orderC1].second.push_back(orderC2);
                G.v[orderC2].first++;
                break;
            }
            j++;
        }
    }

    // Khan's algo
    queue<int> expand;
    for (int i = 0; i < letters_seen; i++) {
        if (G.v[i].first == 0) expand.push(i);
    }

    while (!expand.empty()) {
        int node = expand.front();
        expand.pop();
        cout << inverse_order[node];

        for (int i : G.v[node].second) {
            G.v[i].first--;
            if (G.v[i].first == 0) expand.push(i);
        }
    }
    cout << endl;
    return 0;
}
