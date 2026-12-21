// BOJ 23090 - 난민
// 난이도: Platinum V
// 푼 날짜: 2023-11-19
// https://www.acmicpc.net/problem/23090

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    ll xs = 0;
    ll ylow = 0;
    ll yhigh = 0;
    
    priority_queue<ll> pq_low;
    priority_queue<ll, vector<ll>, greater<ll>> pq_high;
    
    for (int i = 0; i < n; i++) {
        ll x, y;
        cin >> x >> y;
        
        xs += abs(x);
        
        pq_low.push(y);
        ylow += y;
        
        while (!pq_low.empty() && !pq_high.empty() && pq_low.top() > pq_high.top()) {
            ll lt = pq_low.top();
            ll ht = pq_high.top();
            
            pq_low.pop();
            pq_high.pop();
            
            pq_low.push(ht);
            pq_high.push(lt);
            
            ylow += ht - lt;
            yhigh += lt - ht;
        }
        
        while (pq_low.size() > pq_high.size() + 1) {
            ll lt = pq_low.top();
            pq_high.push(lt);
            pq_low.pop();
            
            ylow -= lt;
            yhigh += lt;
        }
            
            
        ll ny = pq_low.top();
        ll ls = pq_low.size();
        ll hs = pq_high.size();
        
        ll value = xs + ny * ls - ylow + yhigh - ny * hs;
        
        if (!pq_high.empty()) {
            ll ny2 = pq_high.top();
            ll v2 = xs + ny2 * ls - ylow + yhigh - ny2 * hs;
            
            if (v2 < value) {
                ny = ny2;
                value = v2;
            }
        }
        
        cout << ny << " " << value << "\n";
    }
}
