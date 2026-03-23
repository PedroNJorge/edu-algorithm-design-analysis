#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int NUM_COINS = 6;

bool can_give_coins(int coins[]) {
    for (int i = 0; i < NUM_COINS; i++) {
        if (coins[i] != 0) return true;
    }
    return false;
}

int main() {
    static unordered_map<int, int> coinValueIndex = {
        {2, 0},
        {1, 1},
        {50, 2},
        {20, 3},
        {10, 4},
        {5, 5}
    };

    static unordered_map<int, int> coinIndexValue = {
        {0, 200},
        {1, 100},
        {2, 50},
        {3, 20},
        {4, 10},
        {5, 5}
    };


    int coins[NUM_COINS]; // 2; 1; 50; 20; 10; 5
    for (int i = 0; i < NUM_COINS; i++) { cin >> coins[i]; }

    int total_transactions = 0, retained_transactions = 0;
    int total_retained = 0;

    int euros, cents;
    while (cin >> euros >> cents) {
        if (euros == 0 && cents == 0) break;

        // Process transaction
        total_transactions++;

        // cout << "CURRENT TRANSACTION: " << total_transactions << endl;
        // cout << "RETAINED TRANSACTION: " << retained_transactions << endl;
        int pay = 100*euros + cents;

        // cout << "To pay: " << pay << endl;

        // Add coins to the machine
        int coin;
        while (cin >> coin) {
            if (coin == 0) break;
            int coin_value = coinIndexValue[coinValueIndex[coin]];
            pay -= coin_value;
            coins[coinValueIndex[coin]]++;
        }

        // cout << "PAYOUT: " << pay << endl;
        if (pay == 0) continue;
        else if (pay < 0) pay = pay*(-1);

        // Pay remainder
        int j = 0; // coint to use
        while (pay > 0 && can_give_coins(coins) && j < NUM_COINS) {
            if (coins[j] && pay - coinIndexValue[j] >= 0) {
                coins[j]--;
                pay -= coinIndexValue[j];
            } else j++;
        }

        // cout << "LEFT TO PAY: " << pay << "\n" << endl;

        if (pay != 0) {
            retained_transactions++;
            total_retained += pay;
        }
    }

    int euros_retained = total_retained / 100;
    int cents_retained = total_retained - euros_retained;

    cout << euros_retained << " " << cents_retained << endl;
    cout << retained_transactions << "/" << total_transactions << endl;
    return 0;
}
