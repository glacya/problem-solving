// BOJ 10942 - 팰린드롬?
// 난이도: Gold IV
// 푼 날짜: 2023-06-23
// https://www.acmicpc.net/problem/10942

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

bool comp(const pair<int, int> &p1, const pair<int, int> &p2) {
    if (p1.first == p2.first) return p1.second < p2.second;
    return p1.first < p2.first;
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N;
    cin >> N;
    
    vector<int> s(N);
    vector<vector<bool>> query(N, vector<bool>(N, false));
    
    for (int i = 0; i < N; i++) {
        cin >> s[i];
    }
    
    // vector<pair<int, int>> palins;
    
    for (int index = 0; index < s.size(); index++) {
        // cout << "At index " << index << "\n";
        int i1 = index + 2;
        if (index + 1 < s.size() && s[index + 1] == s[index]) {
            while (i1 < s.size()) {
                if (s[i1] != s[2 * index + 1 - i1]) break;
                query[2 * index + 2 - i1][i1 - 1] = true;
                // palins.push_back(make_pair(2 * index + 2 - i1, i1 - 1));
                // cout << "\tFound palindrome from " << 2 * index + 2 - i1 << " to " << i1 - 1 << "\n";
                i1++;
            }
            query[2 * index + 2 - i1][i1 - 1] = true;
            // palins.push_back(make_pair(2 * index + 2 - i1, i1 - 1));
            // cout << "\tFound palindrome from " << 2 * index + 2 - i1 << " to " << i1 - 1 << "\n";
        }
        
        int i2 = index + 2;
        if (index + 2 < s.size() && s[index + 2] == s[index]) {
            while (i2 < s.size()) {
                if (s[i2] != s[2 * index + 2 - i2]) break;
                query[2 * index + 3 - i2][i2 - 1] = true;
                // palins.push_back(make_pair(2 * index + 3 - i2, i2 - 1));
                // cout << "\tFound palindrome from " << 2 * index + 3 - i2 << " to " << i2 - 1 << "\n";
                i2++;
            }
            query[2 * index + 3 -i2][i2 - 1] = true;
            // palins.push_back(make_pair(2 * index + 3 - i2, i2 - 1));
            // cout << "\tFound palindrome from " << 2 * index + 3 - i2 << " to " << i2 - 1 << "\n";
        }
        // cout << "\t\tdp[" << index << "] = " << dp[index] << "\n";
    }
    
    // sort(palins.begin(), palins.end(), comp);
    
    // cout << "Palindrome indices:\n";
    // for (auto p: palins) {
    //     cout << p.first << " " << p.second << "\n";
    // }
    // cout << "Answers:\n";
    
    int M;
    cin >> M;
    
    for (int i = 0; i < M; i++) {
        int S, E;
        cin >> S >> E;
        
        if (--S == --E) cout << "1\n";
        else {
            if (query[S][E]) {
                cout << "1\n";
            }
            else {
                cout << "0\n";
            }
        }
    }

    return 0;
}
