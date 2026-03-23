#include <iostream>
#include <algorithm>
#include <climits>
#include <vector>

using namespace std;

int main() {
    int num_rotas, n, start, end;
    cin >> num_rotas >> n >> start >> end;

    int r = -1, p = INT_MAX, c = INT_MIN;
    for (int curRota = 1; curRota <= num_rotas; curRota++) {
        int k;
        cin >> k;

        vector<int> locais;
        vector<pair<int, int>> problema_lugar;
        for (int i = 0; i < k-1; i++) {
            int V, P, D;
            cin >> V >> P >> D;
            locais.push_back(V);
            problema_lugar.push_back({P, D});
        }
        int last_local;
        cin >> last_local;
        locais.push_back(last_local);


        // Check if S and T are part of the route
        // and if so check if they appear in the order
        // S ...->... T
        auto Sit = find(locais.begin(), locais.end(), start);
        auto Tit = find(locais.begin(), locais.end(), end);

        if (Sit == locais.end() || Tit == locais.end()) continue;  // not found in route 
        else if (Sit > Tit) continue;  // Incorrect order: T -> S


        // Check only route in S ... T
        int start_idx = Sit - locais.begin();
        int end_idx = Tit - locais.begin();

        int p_count = 0, min_seats = INT_MAX;
        bool possibleRoute = true;
        for (int i = 0; i < end_idx; i++) {
            int p_i = problema_lugar[i].first;
            p_count += p_i;
        }
        for (int i = start_idx; i < end_idx; i++) {
            int d_i = problema_lugar[i].second;

            if (d_i < n) {
                possibleRoute = false;
                break;
            }

            if (d_i < min_seats) min_seats = d_i;
        }

        if (!possibleRoute) continue;

        if (p_count < p || (p_count == p && min_seats > c)) {
            r = curRota;
            p = p_count;
            c = min_seats;
        }
    }

    if (r == -1) cout << "Impossivel" << endl;
    else cout << "Rota = " << r << " Probs = " << p << " Lugares = " << c << endl;

    return 0;
}
