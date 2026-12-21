// BOJ 28446 - 볼링공 찾아주기
// 난이도: Silver IV
// 푼 날짜: 2023-08-13
// https://www.acmicpc.net/problem/28446

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int M;
    cin >> M;
    
    unordered_map<int, int> locker;
    while (M--) {
        int query;
        cin >> query;
        
        if (query == 1) {
            int x, w;
            cin >> x >> w;
            locker[w] = x;
        }
        else {
            int w;
            cin >> w;
            
            cout << locker[w] << "\n";
        }
    }
    
    return 0;
}
