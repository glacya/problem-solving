// BOJ 11689 - GCD(n, k) = 1
// 난이도: Gold I
// 푼 날짜: 2023-03-31
// https://www.acmicpc.net/problem/11689

#include <iostream>
#include <vector>

using namespace std;

int main(void) {
    vector<bool> is_prime(1000001, true);
    vector<long long> primes;
    
    for (int i = 2; i < 1000001; i++) {
        if (is_prime[i]) {
            for (int j = 2; i * j < 1000001; j++) {
                is_prime[i * j] = false;
            }
            primes.push_back((long long) i);
        }
    }
    
    long long n;
    cin >> n;
    
    long long totient = n;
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

    
    return 0;
}
