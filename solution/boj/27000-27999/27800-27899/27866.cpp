// BOJ 27866 - 문자와 문자열
// 난이도: Bronze V
// 푼 날짜: 2023-06-06
// https://www.acmicpc.net/problem/27866

#include <iostream>
#include <string>
using namespace std;
int main(){
    string s;
    int n;
    cin >> s >> n;
    
    cout << s[n - 1];
    return 0;
}
