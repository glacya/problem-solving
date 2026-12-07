// BOJ 11003 - 최솟값 찾기
// 난이도: Gold I
// 푼 날짜: 2023-09-16
// https://www.acmicpc.net/problem/11003

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n, l;
    cin >> n >> l;
    
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        int left = max(i - l + 1, 0);
        
        pq.push(make_pair(x, i));
        
        while (pq.top().second < left) {
            pq.pop();
        }
        
        cout << pq.top().first << " ";
    }
}
