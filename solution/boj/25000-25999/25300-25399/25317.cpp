// BOJ 25317 - functionx
// 난이도: Platinum III
// 푼 날짜: 2023-11-07
// https://www.acmicpc.net/problem/25317

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> segtree;

class Frac {
public:
    xll x;
    xll y;
    int rev;
    
    Frac() {}
    Frac(xll x, xll y, int rev) {
        this->x = x;
        this->y = y;
        this->rev = rev;
    }
    
    bool operator<(const Frac &f) const {
        return this->x * f.y < this->y * f.x;
    }
    
    bool operator==(const Frac &f) const {
        return !((*this) < f) && !(f < (*this));
    }
};

void update(int x, int v, int l, int r, int index) {
    if (l == r) {
        segtree[index] += v;
        return;
    }
    
    int mid = (l + r) / 2;
    
    if (x <= mid) {
        update(x, v, l, mid, 2 * index);
    }
    else {
        update(x, v, mid + 1, r, 2 * index + 1);
    }
    
    segtree[index] = segtree[2 * index] + segtree[2 * index + 1];
}

int query(int a, int b, int l, int r, int index) {
    if (l >= a && r <= b) {
        return segtree[index];
    }
    
    if (l > b || r < a) {
        return 0;
    }
    
    if (a > b) return 0;
    
    int mid = (l + r) / 2;
    
    return query(a, b, l, mid, 2 * index) + query(a, b, mid + 1, r, 2 * index + 1);
}

int main() {
    fastio;
    
    int q;
    cin >> q;
    
    segtree = vector<int>(4 * q);
    
    vector<tuple<Frac, int, int>> cords(q);
    vector<int> specials(q);
    
    auto cmp1 = [](const tuple<Frac, int, int> &p1, const tuple<Frac, int, int> &p2) -> bool {
        return get<0>(p1) < get<0>(p2);
    };
    auto cmp2 = [](const tuple<Frac, int, int> &p1, const tuple<Frac, int, int> &p2) -> bool {
        return get<1>(p1) < get<1>(p2);
    };
    
    for (int i = 0; i < q; i++) {
        int t;
        cin >> t;
        
        if (t == 1) {
            ll a, b;
            cin >> a >> b;
            
            if (a == 0) {
                if (b < 0) specials[i] = 1;
                else if (b == 0) specials[i] = 2;
                
                Frac f((xll) -2e18, (xll) 1, 0);
                cords[i] = make_tuple(f, i, t);
            }
            else {
                int rev = 0;
                if (a < 0) {
                    a = -a;
                    b = -b;
                    rev = 1;
                }
                
                Frac f((xll) -b, (xll) a, rev);
                cords[i] = make_tuple(f, i, t);
            }
        }
        else {
            ll c;
            cin >> c;
            
            Frac f((xll) c, (xll) 1, 0);
            cords[i] = make_tuple(f, i, t);
        }
    }
    
    sort(cords.begin(), cords.end(), cmp1);
    
    Frac last((xll) -2e18, (xll) 1, 0);
    int v = 1;
    
    for (int i = 0; i < q; i++) {
        Frac &f = get<0>(cords[i]);
        
        if (f == last) {
            f = Frac(v, 1, f.rev);
        }
        else {
            last = f;
            f = Frac(++v, 1, f.rev);
        }
    }
    
    sort(cords.begin(), cords.end(), cmp2);
    
    bool now_zero = false;
    int highest = 0;
    
    for (int i = 0; i < q; i++) {
        Frac f;
        int t;
        tie(f, std::ignore, t) = cords[i];
        
        int v = (int) f.x;
        int rev = f.rev;
        
        if (t == 1) {
            if (specials[i] == 1) {
                highest++;
            }
            else if (specials[i] == 2) {
                now_zero = true;
            }
            else {
                if (rev) {
                    highest++;
                }
                update(v, 1, 1, q, 1);
            }
        }
        else {
            if (now_zero) {
                cout << "0\n";
                continue;
            }
            int eq_elem = query(v, v, 1, q, 1);
            
            if (eq_elem > 0) {
                cout << "0\n";
            }
            else {
                int minus_elem = query(v + 1, q, 1, q, 1);
                
                if ((minus_elem % 2) ^ (highest % 2)) {
                    cout << "-\n";
                }
                else {
                    cout << "+\n";
                }
            }
        }
    }
}
