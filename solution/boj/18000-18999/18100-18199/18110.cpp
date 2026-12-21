// BOJ 18110 - solved.ac
// 난이도: Silver IV
// 푼 날짜: 2023-06-06
// https://www.acmicpc.net/problem/18110

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int rounding(int numer, int denom) {
    int value = numer / denom;
    
    if ((numer % denom) * 2 >= denom) {
        value++;
    }
    return value;
}

int main(void) {
    int n;
    cin >> n;
    
    vector<int> votes(n);
    
    for (int i = 0; i < n; i++) {
        cin >> votes[i];
    }
    
    if (n == 0) {
        cout << 0;
        return 0;
    }
    
    sort(votes.begin(), votes.end());
    
    int exclude_count = rounding(n * 15, 100);
    
    int total = 0;
    for (int i = exclude_count; i < n - exclude_count; i++) {
        total += votes[i];
    }
    
    int average = rounding(total, n - 2 * exclude_count);
    cout << average;
    
    return 0;
}
