// BOJ 29699 - Welcome to SMUPC!
// 난이도: Bronze V
// 푼 날짜: 2023-09-09
// https://www.acmicpc.net/problem/29699

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    int n;
    cin >> n;
    
    string s = "WelcomeToSMUPC";
    
    cout << s[(n - 1) % 14];
    
    return 0;
}
