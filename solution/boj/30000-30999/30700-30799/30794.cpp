// BOJ 30794 - 가희와 클럽 오디션 1
// 난이도: Bronze IV
// 푼 날짜: 2023-12-03
// https://www.acmicpc.net/problem/30794

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    string s;
    
    cin >> n >> s;
    
    if (s == "miss") cout << 0;
    else if (s == "bad") cout << n * 200;
    else if (s == "cool") cout << n * 400;
    else if (s == "great") cout << n * 600;
    else cout << n * 1000;
}
