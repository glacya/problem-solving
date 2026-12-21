// BOJ 20257 - Make Numbers
// 난이도: Gold V
// 푼 날짜: 2023-05-30
// https://www.acmicpc.net/problem/20257

#include <iostream>
#include <unordered_set>
#include <vector>

using namespace std;

constexpr int concat = -1e9;
constexpr int mul = -1e9 + 1;
constexpr int sub = -1e9 + 2;
constexpr int add = -1e9 + 3;

void make_permut(vector<vector<int>> &permutation, vector<int> &current) {
    if (current.size() == 4) {
        permutation.push_back(vector<int>(current));
        return;
    }
    
    for (int i = 0; i < 4; i++) {
        bool used = false;
        for (int x: current) {
            if (x == i) {
                used = true;
                break;
            }
        }
        
        if (!used) {
            vector<int> next(current);
            next.push_back(i);
            make_permut(permutation, next);
        }
    }
    
    return;
}

int main()
{
    vector<int> n(4);
    
    for (int i = 0; i < 4; i++) {
        cin >> n[i];
    }
    
    vector<vector<int>> permutation;
    
    vector<int> zv;
    make_permut(permutation, zv);
    
    vector<vector<int>> operations;
    
    for (int i = concat; i <= add; i++) {
        for (int j = concat; j <= add; j++) {
            for (int k = concat; k <= add; k++) {
                if (!(i == concat && j == concat && k == concat)) {
                    operations.push_back({i, j, k});
                }
            }
        }
    }
    
    unordered_set<int> values;
    
    for (auto p: permutation) {
        for (auto op: operations) {
            vector<int> terms(7);
            for (int i = 0; i < 7; i++) {
                if (i % 2) {
                    terms[i] = op[i / 2];
                }
                else {
                    terms[i] = n[p[i / 2]];
                }
            }
            
            vector<int> after_concat;
            for (int i = 0; i < 7; i++) {
                if (terms[i] == concat) {
                    int back = after_concat.back();
                    after_concat.pop_back();
                    after_concat.push_back(back * 10 + terms[i + 1]);
                    i++;
                }
                else {
                    after_concat.push_back(terms[i]);
                }
            }
            
            vector<int> after_mul;
            for (int i = 0; i < after_concat.size(); i++) {
                if (after_concat[i] == mul) {
                    int back = after_mul.back();
                    after_mul.pop_back();
                    after_mul.push_back(back * after_concat[i + 1]);
                    i++;
                }
                else {
                    after_mul.push_back(after_concat[i]);
                }
            }
            
            int total = 0;
            bool plus = true;
            for (int i = 0; i < after_mul.size(); i++) {
                if (after_mul[i] == add) {
                    plus = true;
                }
                else if (after_mul[i] == sub) {
                    plus = false;
                }
                else {
                    total += (plus ? 1 : -1) * after_mul[i];
                }
            }
            
            if (total >= 0 && values.find(total) == values.end()) {
                values.insert(total);
            }
        }
    }
    
    cout << values.size();

    return 0;
}
