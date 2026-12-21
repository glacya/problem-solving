// BOJ 29198 - 이번에는 C번이 문자열
// 난이도: Silver III
// 푼 날짜: 2023-08-18
// https://www.acmicpc.net/problem/29198

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

ll gcd(ll x, ll y) {
    ll a = max(x, y);
    ll b = min(x, y);
    
    if (a == b) return a;
    if (b == 0) return a;
    if (b == 1) return 1;
    
    return gcd(b, a % b);
}

bool cmp(const vector<int> &v1, const vector<int> &v2) {
    for (int i = 0; i < 26; i++) {
        if (v1[i] != v2[i]) {
            return v1[i] > v2[i];
        }
    }
    return false;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N, M, K;
    cin >> N >> M >> K;
    
    vector<vector<int>> freqs(N, vector<int>(26));
    
    for (int i = 0; i < N; i++) {
        string s;
        cin >> s;
        
        for (int j = 0; j < M; j++) {
            freqs[i][s[j] - 'A']++;    
        }
    }
    
    sort(freqs.begin(), freqs.end(), cmp);
    
    vector<int> outfreq(26);
    for (int i = 0; i < K; i++) {
        for (int j = 0; j < 26; j++) {
            outfreq[j] += freqs[i][j];
        }
    }
    
    for (int i = 0; i < 26; i++) {
        cout << string(outfreq[i], (char) (i + 'A'));
    }

    return 0;
}
