// BOJ 10807 - 개수 세기
// 난이도: Bronze V
// 푼 날짜: 2023-10-28
// https://www.acmicpc.net/problem/10807

#include <bits/stdc++.h>

using namespace std;

int main() {
    int n; cin >> n;
    
    map<int,int>m;
   for (int i=0;i<n;i++) {
      int x; cin>>x; m[x]++;
   }
    int v;
    cin>>v;
    
    cout<<m[v];
}
