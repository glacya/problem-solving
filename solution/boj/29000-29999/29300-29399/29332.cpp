// BOJ 29332 - 보물 지도
// 난이도: Bronze II
// 푼 날짜: 2023-08-27
// https://www.acmicpc.net/problem/29332

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

constexpr int inf = 2e9;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;
    
    int left_limit = -inf;
    int right_limit = inf;
    int up_limit = inf;
    int down_limit = -inf;
    
    while (n--) {
        int x, y;
        char d;
        
        cin >> x >> y >> d;
        
        switch (d) {
            case 'R': {
                left_limit = max(x, left_limit);
                break;
            }
            case 'L': {
                right_limit = min(x, right_limit);
                break;
            }
            case 'D': {
                up_limit = min(y, up_limit);
                break;
            }
            case 'U': {
                down_limit = max(y, down_limit);
                break;
            }
        }
    }
    
    if (right_limit == inf || left_limit == -inf || up_limit == inf || down_limit == -inf) {
        cout << "Infinity";
    }
    else {
        int width = right_limit - left_limit - 1;
        int height = up_limit - down_limit - 1;
        
        ll ans = (ll) width * (ll) height;
        cout << ans;
    }
    
    return 0;
}
