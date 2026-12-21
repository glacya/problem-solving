// BOJ 29158 - 큰 수 만들기 게임
// 난이도: Platinum IV
// 푼 날짜: 2023-09-02
// https://www.acmicpc.net/problem/29158

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

bool cmp(const string &s1, const string &s2) {
    if (s1.size() != s2.size()) {
        return s1.size() < s2.size();
    }
    
    for (int i = 0; i < s1.size(); i++) {
        if (s1[i] != s2[i]) {
            return s1[i] < s2[i];
        }
    }
    return false;
}

string add(string &s1, string &s2) {
    // cout << s1 << " " << s2 << "\n";
    int d = max(s1.size(), s2.size());
    
    int index = 1;
    int n1 = s1.size();
    int n2 = s2.size();
    
    vector<int> ans(d + 1);
    
    while (d - index >= 0) {
        if (n1 >= index) {
            ans[d + 1 - index] += s1[n1 - index] - '0';
        }
        if (n2 >= index) {
            ans[d + 1 - index] += s2[n2 - index] - '0';
        }
        
        if (ans[d + 1 - index] > 9) {
            ans[d - index]++;
            ans[d + 1 - index] -= 10;
        }
        index++;
    }
    
    string s;
    for (int i = 0; i <= d; i++) {
        if (i == 0 && ans[i] == 0) continue;
        
        s += (ans[i] + '0');
    }
    return s;
}

void try_seq(string &max_str, vector<string> &fs, int index, vector<bool> &visited, string em) {
    int n = fs.size();
    
    if (index == n) {
        max_str = max(max_str, em);
        return;
    }
    
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            visited[i] = true;
            try_seq(max_str, fs, index + 1, visited, em + fs[i]);
            visited[i] = false;
        }
    }
}

int main() {
    fastio;
    
    ll n;
    cin >> n;
    
    vector<string> factors(50);
    int fi = 0;
    ll keep = n;
    
    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0) {
                factors[fi++] = to_string(i);
                n /= i;
            }
        }
    }
    if (n > 1) {
        factors[fi++] = to_string(n);
    }
    factors.resize(fi);
    
    vector<vector<string>> fs(10);
    map<string, int> freq;
    
    for (int i = 0; i < fi; i++) {
        freq[factors[i]]++;
    }
    
    for (pair<string, int> p: freq) {
        string comp;
        for (int i = 0; i < p.second; i++) {
            comp += p.first;
        }
        fs[p.first[0] - '0'].push_back(comp);
    }
    
    string s;
    vector<string> max_str(10);
    for (int i = 9; i >= 1; i--) {
        vector<bool> visited(fs[i].size());
        string em;
        try_seq(max_str[i], fs[i], 0, visited, em);
        s += max_str[i];
    }
    
    if (keep == 2) {
        string one = "1";
        cout << add(s, one);
        return 0;
    }
    
    int log_lim = floor(log2((double) (keep - 1)));
    
    ll value = 1;
    for (int i = 0; i < log_lim; i++) {
        value *= 2;
    }
    // cout << keep << "\n";
    // cout << value << "\n" << value / 2 * 3 << "\n";
    
    string output((size_t) (log_lim - 1), '2');
    if (value / 2 * 3 < keep) {
        output = "3" + output;
    }
    else {
        output = "2" + output;
    }
    
    cout << add(s, output);
    
    return 0;
}
