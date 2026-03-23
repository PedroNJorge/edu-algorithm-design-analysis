#include <iostream>
#include <vector>
#include <set>

using namespace std;

int main() {
    int N_small, C_big, N_big, K, L;
    cin >> N_small >> C_big >> N_big >> K >> L;
    vector<int> bigs(N_big, C_big);
    vector<int> small;
    set<int> diff_types;

    for (int i = 0; i < N_small; i++) {
        int c_i;
        cin >> c_i;
        small.push_back(c_i);
        diff_types.insert(c_i);
    }

    int t = diff_types.size();

    bool apressada_works = true;
    int failed_idx = -1;
    for (int i = 0; i < N_small; i++) {
        bool could_store = false;
        int c = small[i];
        for (int j = 0; j <= i; j++) {
            int cap = bigs[j];
            if (cap - c >= 0) {
                bigs[j] -= c;
                could_store = true;
                break;
            }
        }

        if (!could_store) {
            apressada_works = false;
            failed_idx = i;
            break;
        }
    }

    int F = -1, M = -1;
    if (!apressada_works) {
        cout << "Apressada falha para mala " << failed_idx << endl;
        cout << "Fracionaria requer " << F << "e otima " << M << endl;
    } else {
        int malas_usadas = 0;
        if (bigs[0] != C_big) malas_usadas++;
        cout << bigs[0];
        for (int i = 1; i < N_big; i++) {
            if (bigs[i] != C_big) malas_usadas++;
            cout << " " << bigs[i];
        }
        cout << endl;

        if (N_small > L || t > K) cout << "Boa arrumacao?" << endl;
        else if (N_small <= L && t <= K) cout << "Otima requer " << M << " malas" << endl;
    }


    return 0;
}
