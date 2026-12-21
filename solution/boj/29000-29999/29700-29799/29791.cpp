// BOJ 29791 - 에르다 노바와 오리진 스킬
// 난이도: Silver IV
// 푼 날짜: 2023-09-08
// https://www.acmicpc.net/problem/29791

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9 + 7;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    set<int> nova;
    set<int> origin;
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        nova.insert(x);
    }
    
    for (int i = 0; i < m; i++) {
        int x;
        cin >> x;
        origin.insert(x);
    }
    
    int last_nova = -360;
    int last_origin = -360;
    int nova_count = 0;
    int origin_count = 0;
    
    for (int nv: nova) {
        if (nv - last_nova >= 100) {
            last_nova = nv;
            nova_count++;
        }
    }
    
    for (int ov: origin) {
        if (ov - last_origin >= 360) {
            last_origin = ov;
            origin_count++;
        }
    }
    cout << nova_count << " " << origin_count;
    
    return 0;
}
