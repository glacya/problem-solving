// BOJ 28445 - 알록달록 앵무새
// 난이도: Silver V
// 푼 날짜: 2023-08-13
// https://www.acmicpc.net/problem/28445

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_set>

using namespace std;
typedef long long ll;

int main() {
    vector<string> colors;
    
    for (int i = 0; i < 4; i++) {
        string co;
        cin >> co;
        
        bool ok = true;
        for (string s: colors) {
            if (s == co) {
                ok = false;
                break;
            }
        }
        
        if (ok) colors.push_back(co);
    }
    
    sort(colors.begin(), colors.end());
    
    for (string s1: colors) {
        for (string s2: colors) {
            cout << s1 << " " << s2 << "\n";
        }
    }
    
    return 0;
}
