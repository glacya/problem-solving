// BOJ 24511 - queuestack
// 난이도: Silver III
// 푼 날짜: 2026-12-28
// https://www.acmicpc.net/problem/24511

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<bool> is_queue(n);
    stack<int> st;
    queue<int> q;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        is_queue[i] = (x == 0);
    }

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        if (is_queue[i]) st.push(x);
    }

    while (!st.empty()) {
        q.push(st.top());
        st.pop();
    }

    int m;
    cin >> m;

    for (int i = 0; i < m; i++) {
        int x;
        cin >> x;

        if (q.empty()) {
            cout << x << " ";
        }
        else {
            cout << q.front() << " ";
            q.pop();
            q.push(x);
        }

    }

    return 0;
}
