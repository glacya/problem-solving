// BOJ 10464 - XOR
// 난이도: Gold IV
// 푼 날짜: 2023-03-02
// https://www.acmicpc.net/problem/10464

#include <iostream>

using namespace std;

int acc_xor(int n) {
    switch (n % 4) {
        case 0:
            return n;
        case 1:
            return 1;
        case 2:
            return n + 1;
        case 3:
            return 0;
        default:
            return -1;
    }
}

int main() {
    int T;
    cin >> T;
    
    for (int t = 0; t < T; t++) {
        int S, F;
        cin >> S >> F;
        
        int result = acc_xor(S - 1) ^ acc_xor(F);
        
        cout << result << endl;
    }

    return 0;
}
