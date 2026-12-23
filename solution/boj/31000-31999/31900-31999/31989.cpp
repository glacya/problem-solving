// BOJ 31989 - 기숙사 택배물 배달
// 난이도: Gold IV
// 푼 날짜: 2025-07-10
// https://www.acmicpc.net/problem/31989

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

ll mod = 1000000007;

ll gcd(ll a, ll b) {
    if (a == b) return a;
    if (a < b) swap(a, b);
    if (b == 1) return 1;
    if (b == 0) return a;

    return gcd(b, a % b);
}

class IntegerFraction {
    public:
    ll numerator;
    ll denominator;

    IntegerFraction(ll a, ll b) {
        this->numerator = a;
        this->denominator = b;
    }

    IntegerFraction operator+(IntegerFraction &infrac) {
        ll new_denom = this->denominator * infrac.denominator;
        ll new_numer = this->numerator * infrac.denominator + infrac.numerator * this->denominator;

        ll g = gcd(new_denom, new_numer);

        return IntegerFraction(new_numer / g, new_denom / g);
    }

    IntegerFraction operator*(ll x) {
        ll g = gcd(this->numerator * x, this->denominator);
        return IntegerFraction(this->numerator * x / g, this->denominator / g);
    }

    IntegerFraction operator*(IntegerFraction &infrac) {
        ll new_denom = this->denominator * infrac.denominator;
        ll new_numer = this->numerator * infrac.numerator;
        ll g = gcd(new_denom, new_numer);

        return IntegerFraction(new_numer / g, new_denom / g);
    }
};

int main() {
    fastio;

    int n, m;
    cin >> n >> m;

    vector<ll> x(2 * n + 2);

    for (int i = 1; i <= 2 * n + 1; i++) {
        cin >> x[i];
    }

    ll total_time = 0;

    vector<ll> weights(2 * n + 2);

    ll left_sum = 0;
    ll right_sum = 0;

    for (int i = 0; i < m; i++) {
        ll p, w;
        cin >> p >> w;

        weights[p] += w;

        if (p < n + 1) {
            left_sum += w;
        }
        else if (p > n + 1) {
            right_sum += w;
        }
    }

    // Left
    if (left_sum > 0) {
        for (int i = n; i >= 1; i--) {
            total_time += left_sum * (x[i + 1] - x[i]);

            left_sum -= weights[i];

            if (left_sum == 0) {
                total_time += 2ll * (x[n + 1] - x[i]);
                break;
            }
        }
    }

    // Right
    if (right_sum > 0) {
        for (int i = n + 2; i <= 2 * n + 1; i++) {
            total_time += right_sum * (x[i] - x[i - 1]);

            right_sum -= weights[i];

            if (right_sum == 0) {
                total_time += 2ll * (x[i] - x[n + 1]);
                break;
            }
        }
    }

    cout << total_time << "\n";
}
