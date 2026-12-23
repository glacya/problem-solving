// BOJ 30804 - 과일 탕후루
// 난이도: Silver II
// 푼 날짜: 2023-11-26
// https://www.acmicpc.net/problem/30804

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<bitset<200000>> nums(10);
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        nums[x].set(i);
    }
    
    int glmax = 0;
    for (int i = 1; i <= 9; i++) {
        for (int j = i + 1; j <= 9; j++) {
            bitset<200000> bm = nums[i] | nums[j];
            
            int li = -1;
            int lmax = 0;
            for (int t = 0; t < n; t++) {
                if (bm[t]) {
                    lmax = max(lmax, t - li);
                }
                else {
                    li = t;
                }
            }
            
            glmax = max(lmax, glmax);
        }   
    }
    
    cout << glmax;
}
