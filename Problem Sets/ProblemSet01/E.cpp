#include <iostream>
#include <string>

using namespace std;

string manual_sum(string a, string b) {
    if (a.empty()) return b;
    else if (b.empty()) return a;

    int i = a.length() - 1;
    int j = b.length() - 1;
    string result = "";
    int carry = 0;
    
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        
        carry = sum / 10;
        result = char(sum % 10 + '0') + result;
    }
    
    return result;
}

string sq(string a) {
    string result = "";
    int n = a.length();

    for (int i = n-1; i >= 0; i--) {
        int d1 = a[i] - '0';
        int carryIn = 0, carryOut;
        string sum = "";
        for (int j = 0; j < n-i-1; j++) { sum = "0" + sum; }

        for (int j = n-1; j >= 0; j--) {
            carryOut = 0;
            int d2 = a[j] - '0';

            int prod = d1*d2 + carryIn;

            carryOut = prod / 10;
            char r = prod % 10 + '0';

            sum = r + sum;
            carryIn = carryOut;
        }
        if (carryIn) sum = (char)(carryIn + '0') + sum;

        result = manual_sum(sum, result);
    }

    return result;
}

int main() {
    int m, n;
    cin >> m >> n;

    string seed = "";
    for (int i = 0; i < 2*n; i++) {
        int digit;
        cin >> digit;
        seed += to_string(digit);
    }

    // First m seeds
    for (int i = 0; i < m; i++) {
        string squared = sq(seed);

        // Extract seed = [n][2n][n]
        while (squared.length() < (size_t)4*n) { squared = "0" + squared; }

        seed = squared.substr(n, 2*n);
        cout << "0," << seed << endl;
    }
    return 0;
}
