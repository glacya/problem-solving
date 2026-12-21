// BOJ 29196 - 소수가 아닌 수 2
// 난이도: Bronze I
// 푼 날짜: 2023-08-18
// https://www.acmicpc.net/problem/29196

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main()
{
    string ks;
    cin >> ks;
    
    double k = stod(ks);
    ll kl = stol(ks.substr(2));
    
    ll den = 1;
    int i = 0;
    while (i < ks.size() - 2) {
        den *= 10;
        i++;
    }
    
    cout << "YES\n";
    cout << kl << " " << den << "\n";
    

    return 0;
}
