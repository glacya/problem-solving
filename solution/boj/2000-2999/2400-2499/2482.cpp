// BOJ 2482 - 색상환
// 난이도: Gold III
// 푼 날짜: 2023-09-24
// https://www.acmicpc.net/problem/2482

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9 + 3;

class Node {
public:
    // 색 1로 시작하는 경우의 수
    ll z = 0;
    // 색 1로 시작하지 않는 경우의 수
    ll nz = 0;
    
    Node() {}
    Node(ll z, ll nz) {
        this->z = z;
        this->nz = nz;
    }
    
    Node operator+(const Node &n) const {
        return Node((this->z + n.z) % mod, (this->nz + n.nz) % mod);
    }
};

int main() {
    fastio;
    
    int n, k;
    cin >> n >> k;
    
    if (k > n / 2) {
        cout << 0;
        return 0;
    }
    
    vector<Node> dp(n, Node(0, 1));
    dp[0] = Node(1, 0);
    
    // 이전 값을 이용해 점화식을 계산합니다.
    for (int i = 1; i < k; i++) {
        vector<Node> next_dp(n);
        
        for (int j = 2; j < n; j++) {
            next_dp[j] = next_dp[j - 1] + dp[j - 2];
        }
        
        dp = next_dp;
    }
    
    // 첫 색과 마지막 색을 동시에 고르는 경우의 수를 제외합니다.
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        if (i < n - 1) {
            ans += dp[i].z;
            ans %= mod;
        }
        ans += dp[i].nz;
        ans %= mod;
    }
    cout << ans;
    
    return 0;
}
