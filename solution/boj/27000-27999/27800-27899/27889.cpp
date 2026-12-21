// BOJ 27889 - 특별한 학교 이름
// 난이도: Bronze V
// 푼 날짜: 2026-12-04
// https://www.acmicpc.net/problem/27889

#include <iostream>
#include <string>

using namespace std;

int main() {
    string s;
    cin >> s;
    
    if (s == "NLCS") {
        cout << "North London Collegiate School";
    }
    else if (s == "BHA") {
        cout << "Branksome Hall Asia";
    }
    else if (s == "KIS") {
        cout << "Korea International School";
    }
    else {
        cout << "St. Johnsbury Academy";
    }
}
