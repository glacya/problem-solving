// BOJ 2744 - 대소문자 바꾸기
// 난이도: Bronze V
// 푼 날짜: 2023-10-29
// https://www.acmicpc.net/problem/2744

#include <bits/stdc++.h>

using namespace std;

int main() {
    string s;
    cin >> s;
    
    for (char c: s) {
        if (c >= 'a' && c <= 'z')
            cout << (char) (c - 'a' + 'A');
        else
            cout << (char) (c - 'A' + 'a');
    }
}
