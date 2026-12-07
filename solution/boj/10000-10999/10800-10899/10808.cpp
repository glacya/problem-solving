// BOJ 10808 - 알파벳 개수
// 난이도: Bronze IV
// 푼 날짜: 2023-12-10
// https://www.acmicpc.net/problem/10808

#include <bits/stdc++.h>

using namespace std;

int main() {
    string s;
    cin >> s;
    
    vector<int> x(26);
    
    for (char c: s) x[c - 'a']++;
    
    for (int i = 0; i < 26; i++) cout << x[i] << " ";
}
