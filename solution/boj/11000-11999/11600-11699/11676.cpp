// BOJ 11676 - Kitchen Combinatorics
// 난이도: Gold II
// 푼 날짜: 2023-07-03
// https://www.acmicpc.net/problem/11676

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9;
bool over_limit = false;

class Dish {
public:
    vector<int> ingredients;
    
    Dish() {}
    Dish(int i) {
        this->ingredients = vector<int>(i);
    }
};

class Number {
public:
    ll upper = 0;
    ll lower = 0;
    
    Number() {}
    Number(ll x) {
        this->upper = x / mod;
        this->lower = x % mod;
    }
    
    Number(ll p, ll q) {
        this->upper = p;
        this->lower = q;
    }
    
    Number multiply(Number n) {
        if (this->upper > 0 && n.upper > 0 && (this->lower > 0 || n.lower > 0)) {
            over_limit = true;
            return Number();
        }
        
        ll new_upper = this->upper * n.lower + this->lower * n.upper;
        ll new_lower = this->lower * n.lower;
        
        if (new_lower >= mod) {
            new_upper += (new_lower / mod);
            new_lower %= mod;
        }
        
        if (new_upper > mod) {
            over_limit = true;
            return Number();
        }
        else if (new_upper == mod && new_lower > 0) {
            over_limit = true;
            return Number();
        }
        
        return Number(new_upper, new_lower);
    }
    
    Number add(Number n) {
        ll new_upper = this->upper + n.upper;
        ll new_lower = this->lower + n.lower;
        
        if (new_lower >= mod) {
            new_upper += (new_lower / mod);
            new_lower %= mod;
        }
        
        if (new_upper > mod) {
            over_limit = true;
            return Number();
        }
        else if (new_upper == mod && new_lower > 0) {
            over_limit = true;
            return Number();
        }
        
        return Number(new_upper, new_lower);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int R, S, M, D, N;
    cin >> R >> S >> M >> D >> N;
    
    vector<vector<bool>> incompatible(S + M + D, vector<bool>(S + M + D, false));
    vector<int> brands(R + 1);
    vector<Dish> dishes(S + M + D);
    
    for (int i = 0; i < R; i++) {
        cin >> brands[i + 1];
    }
    
    for (int i = 0; i < S + M + D; i++) {
        int k;
        cin >> k;
        
        dishes[i] = Dish(k);
        
        for (int j = 0; j < k; j++) {
            cin >> dishes[i].ingredients[j];
        }
    }
    
    for (int i = 0; i < N; i++) {
        int x, y;
        cin >> x >> y;
        
        incompatible[x - 1][y - 1] = true;
        incompatible[y - 1][x - 1] = true;
    }
    
    vector<int> used(R + 1, 0);
    Number dish_case(0);
    for (int s = 0; s < S; s++) {
        Number now_case(1);
        
        Dish &start_dish = dishes[s];
        for (int ing: start_dish.ingredients) {
            used[ing]++;
        }
        
        for (int m = S; m < S + M; m++) {
            if (incompatible[s][m]) continue;
            
            Dish &main_dish = dishes[m];
            for (int ing: main_dish.ingredients) {
                used[ing]++;
            }
            
            for (int d = S + M; d < S + M + D; d++) {
                if (incompatible[s][d] || incompatible[m][d]) continue;
                
                Dish &dessert_dish = dishes[d];
                for (int ing: dessert_dish.ingredients) {
                    used[ing]++;
                }
                
                for (int r = 1; r <= R; r++) {
                    if (used[r] > 0) {
                        now_case = now_case.multiply(brands[r]);
                    }
                }
                dish_case = dish_case.add(now_case);
                now_case = Number(1);
                
                for (int ing: dessert_dish.ingredients) {
                    used[ing]--;
                }
            }
            
            for (int ing: main_dish.ingredients) {
                used[ing]--;
            }
        }
        
        for (int ing: start_dish.ingredients) {
            used[ing]--;
        }
        
        if (over_limit) break;
    }
    
    if (over_limit) {
        cout << "too many";
    }
    else {
        cout << dish_case.upper * mod + dish_case.lower;
    }

    return 0;
}
