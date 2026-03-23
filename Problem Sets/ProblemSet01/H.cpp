#include <iostream>
#include <vector>
#include <string>
#include <set>

using namespace std;

int main() {
    int d, t;
    cin >> d >> t;

    vector<set<int>> impossible;
    vector<set<int>> possible;
    set<int> OneDigitsSolution;
    set<int> DoubleDigitSolution;
    string N;
    for (int i = 0; i < d; i++) {
        impossible.push_back(set<int>());
        possible.push_back(set<int>());
        N += "_";
    }

    for (int i = 0; i < t; i++) {
        string guess, feedback;
        cin >> guess >> feedback;

        for (int j = 0; j < d; j++) {
            if (feedback[j] == 'X') {
                int error = guess[j] - '0';
                impossible[j].insert(error);

                auto it = possible[j].find(error);
                if (it != possible[j].end()) possible[j].erase(it);
            } else if (feedback[j] == '-') {
                int error = guess[j] - '0';
                digitsSolution.insert(error);
                impossible[j].insert(error);

                auto it = possible[j].find(error);
                if (it != possible[j].end()) possible[j].erase(it);

                // The remaining positions could have 'error'
                // Mark them possible if 'error' is not impossible
                for (int k = 0; k < d; k++) {
                    it = impossible[k].find(error);
                    if (k != j && it == impossible[k].end()) possible[k].insert(error);
                }
            } else {  // is digit
                N[j] = feedback[j];
                digitsSolution.insert(feedback[j] + '0');
            }
        }
    }

    bool noRepetition = false;
    if (digitsSolution.size() == (size_t)d) noRepetition = true;

    bool can_guess = true;
    string guess = "";
    for (int i = 0; i < d; i++) {
        /*
        cout << "Fully correct positions: " << N << endl;
        cout << "Current guess: " << guess << endl;
        for (int c = 0; c < d; c++) {
            cout << "Position " << c << ":";
            for (int s : possible[c]) {
                cout << " " << s;
            }
            cout << endl;
        }
        cout << endl;
        */

        if ('0' <= N[i] && N[i] <= '9') guess += N[i];
        else if (possible[i].size() == 0) {
            can_guess = false;
            break;
        } else {
            int digit = *possible[i].begin();
            guess += (char)(digit + '0');

            // Remove digit from the other possible locations
            if (noRepetition) {
                for (int j = i+1; j < d; j++) {
                    auto it = possible[j].find(digit);
                    if (it != possible[j].end()) possible[j].erase(digit);
                }
            }
        }
    }

    if (!can_guess) cout << "AINDA NAO SEI" << endl;
    else cout << "RESPOSTA " << guess << endl;

    return 0;
}
