// BOJ 28176 - Maximum GCD
// 난이도: Gold I
// 푼 날짜: 2023-10-07
// https://www.acmicpc.net/problem/28176

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int gcd(int a, int b) {
    if (a < b) swap(a, b);
    
    if (b == 0) return a;
    
    while (a % b) {
        int temp = b;
        b = a % b;
        a = temp;
        
        if (a < b) swap(a, b);
    }
    return b;
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> arr(n);
    int minv = 2e9;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        arr[i] = x;
        minv = min(minv, arr[i]);
    }
    
    for (int i = 0; i < n; i++) {
        if (arr[i] % minv == 0) {
            continue;
        }
        else if ((arr[i] - 1) / 2 >= minv) {
            continue;
        }
        else {
            minv /= 2;
            break;
        }
    }
    cout << minv;
}
