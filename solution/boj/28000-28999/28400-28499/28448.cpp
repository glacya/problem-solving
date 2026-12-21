// BOJ 28448 - 광기의 PS
// 난이도: Platinum V
// 푼 날짜: 2023-08-13
// https://www.acmicpc.net/problem/28448

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;
typedef long long ll;

bool cmp1(pair<ll, ll> &p1, pair<ll, ll> &p2) {
    return p1.second < p2.second;
}

bool cmp2(pair<ll, ll> &p1, pair<ll, ll> &p2) {
    return p1.first > p2.first;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N;
    ll L;
    cin >> N >> L;
    
    vector<pair<ll, ll>> problems(N);
    
    for (int i = 0; i < N; i++) {
        ll K, T;
        cin >> K >> T;
        
        problems[i] = make_pair(K, T);
    }
    
    sort(problems.begin(), problems.end(), cmp1);
    
    ll total_time = 0;
    int latter_start = N;
    for (int i = 0; i < N; i++) {
        if (problems[i].second > 5) {
            sort(problems.begin() + i, problems.end(), cmp2);
            latter_start = i;
            break;
        }
        total_time += problems[i].second;
    }
    // cout << "total time here: " << total_time << "\n";
    
    ll current_rage = 0;
    for (int i = latter_start; i < N; i++) {
        // cout << "Rage now: " << current_rage << "\n";
        // cout << problems[i].first << " " << problems[i].second << "\n";
        ll rage_amount = problems[i].first * problems[i].second;
        
        current_rage += rage_amount;
        if (current_rage > L) {
            // cout << "Rest for " << current_rage - L << "\n";
            total_time += current_rage - L;
            current_rage = L;
        }
        
        total_time += problems[i].second;
        current_rage -= 5 * problems[i].first;
    }
    
    
    cout << total_time;
    
    return 0;
}
