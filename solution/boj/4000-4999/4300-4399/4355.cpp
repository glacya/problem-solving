// BOJ 4355 - 서로소
// 난이도: Gold I
// 푼 날짜: 2023-03-31
// https://www.acmicpc.net/problem/4355

#include <iostream>
#include <vector>

using namespace std;

int main(void) {
    vector<bool> is_prime(31624, true);
    vector<int> primes;
    
    for (int i = 2; i < 31624; i++) {
        if (is_prime[i]) {
            for (int j = 2; i * j < 31624; j++) {
                is_prime[i * j] = false;
            }
            primes.push_back(i);
        }
    }
    
    while (1) {
        int n;
        cin >> n;
        
        if (n == 0) break;
        if (n == 1) {
            cout << "0\n";
            continue;
        }
        
        int totient = n;
        for (int i = 0; i < primes.size(); i++) {
            bool divided = false;
            while (n % primes[i] == 0) {
                n /= primes[i];
                divided = true;
            }
            if (divided) {
                totient = totient / primes[i] * (primes[i] - 1); 
            }
            if (n == 1) break;
        }
        if (n > 1) totient = totient / n * (n - 1);
        cout << totient << "\n";
    }
    
    return 0;
}
