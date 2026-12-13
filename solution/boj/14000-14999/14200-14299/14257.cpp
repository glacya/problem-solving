// BOJ 14257 - XOR 방정식
// 난이도: Gold II
// 푼 날짜: 2023-07-09
// https://www.acmicpc.net/problem/14257

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
typedef long long ll;

bool impossible = false;

vector<ll> find_cases(vector<bool> &sum_digits, vector<bool> &xor_digits, int index) {
    if (index < 0) return {1, 0};
    
    bool X = xor_digits[index];
    bool S = sum_digits[index];
    
    vector<ll> ans;
    vector<ll> prev = find_cases(sum_digits, xor_digits, index - 1);
    
    if (X) {
        if (S) {
            ans = {prev[0] * 2, 0};
        }
        else {
            ans = {0, prev[1] * 2};
        }
    }
    else {
        if (S) {
            ans = {prev[1], prev[1]};
        }
        else {
            ans = {prev[0], prev[0]};
        }
    }
    
    if (ans[0] + ans[1] == 0) {
        impossible = true;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    ll S;
    ll X;
    cin >> S >> X;
    
    ll step = 0;
    if (S == X) step -= 2;
    
    vector<bool> sum_digits;
    vector<bool> xor_digits;

    while (1) {
        if (!S && !X) break;
        
        sum_digits.push_back(S % 2);
        xor_digits.push_back(X % 2);
        
        S >>= 1;
        X >>= 1;
    }
    
    vector<ll> cases = find_cases(sum_digits, xor_digits, sum_digits.size() - 1);
    
    cout << (impossible ? 0 : cases[0] + step);
    
    return 0;
}
