// BOJ 10434 - 행복한 소수
// 난이도: Silver III
// 푼 날짜: 2023-03-08
// https://www.acmicpc.net/problem/10434

#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

void sieve(vector<bool> &not_prime) {
    for (int i = 2; i < 10001; i++) {
        if (!not_prime[i]) {
            int j = 2;
            while (i * j < 10001) {
                not_prime[i * j] = true;
                j++;
            }
        }
    }
}

int main() {
    int t;
    
    cin >> t;
    
    vector<bool> not_prime(10001, false);
    not_prime[0] = true;
    not_prime[1] = true;
    
    sieve(not_prime);
    
    for (int i = 1; i <= t; i++) {
        int v, num;
        cin >> v >> num;
        unordered_set<int> records;
        bool happy = false;
        
        if (not_prime[num]) {
            cout << v << " " << num << " NO\n";
            continue;
        }
        
        int next = num;
        
        while (records.find(next) == records.end()) {
            int next_num = 0;
            records.insert(next);
            while (next > 0) {
                next_num += (next % 10) * (next % 10);
                next /= 10;
            }
            next = next_num;
            
            if (next == 1) {
                happy = true;
                break;
            }
        }
        
        if (happy) {
            cout << v << " " << num << " YES\n";
        }
        else {
            cout << v << " " << num << " NO\n";
        }
    }
}
