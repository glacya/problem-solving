// BOJ 3948 - 홍준이의 친위대
// 난이도: Platinum V
// 푼 날짜: 2023-07-11
// https://www.acmicpc.net/problem/3948

#include <iostream>
#include <vector>

using namespace std;
typedef long long ll;

class Cases {
public:
    ll large = 0;
    ll small = 0;
    
    Cases(){}
    Cases(ll l, ll s) {
        this->large = l;
        this->small = s;
    }
};

int main() {
    int t;
    cin >> t;
    
    vector<vector<Cases>> dp(21, vector<Cases>(21));
    
    dp[1][1] = Cases(1, 1);
    
    for (int i = 2; i < 21; i++) {
        for (int j = 1; j <= i; j++) {
            for (int k = 1; k < i; k++) {
                if (j > k) {
                    dp[i][j].large += dp[i - 1][k].small;
                }
                else {
                    dp[i][j].small += dp[i - 1][k].large;
                }
            }
        }
    }
    
    for (int i = 0; i < t; i++) {
        ll n;
        cin >> n;
        
        if (n == 1) {
            cout << "1\n";
        }
        else {
            ll total = 0;
            for (int j = 1; j <= n; j++) {
                total += dp[n][j].large;
                total += dp[n][j].small;
            }
            cout << total << "\n";
        }
    }

    return 0;
}
