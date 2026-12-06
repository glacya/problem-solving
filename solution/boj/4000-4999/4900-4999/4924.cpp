// BOJ 4924 - 정수론 싫어
// 난이도: Platinum V
// 푼 날짜: 2023-02-21
// https://www.acmicpc.net/problem/4924

#include <iostream>
#include <ctime>

using namespace std;

void sieve(int limit, bool *number_list) {
    int target_num = 2;
    while (target_num * target_num <= limit) {
        if (!number_list[target_num - 1]) {
            int index = 2 * target_num;
            while (index <= limit) {
                number_list[index - 1] = true;
                index += target_num;
            }
        }
        target_num++;
    }
    return;
}

int q(int n, bool *number_list) {
    if (n == 1) return -1;
    
    if (!number_list[n - 1]) return -2;
    else {
        int len = 0;
        int divide_factor = 2;
        while (divide_factor < 1000 && n > 1) {
            while (number_list[divide_factor - 1]) {
                if (divide_factor == 2) divide_factor++;
                else divide_factor += 2;
            }
            
            while (n % divide_factor == 0) {
                n /= divide_factor;
                len++;
            }
            if (divide_factor == 2) divide_factor++;
            else divide_factor += 2;
        }
        
        if (n > 1) len++;
        
        return len - 1;
    }
}

int largest_range(int lower, int upper, int *q_list, bool* number_list, bool *computed) {
    if (lower == upper) {
        if (computed[lower - 1]) return q_list[lower - 1];
        else return q(lower, number_list);
    };
    
    int global_maximum = 0x80000000;
    int current_sum = 0;
    
    for (int i = lower - 1; i < upper; i++) {
        if (!computed[i]) {
            computed[i] = true;
            q_list[i] = q(i + 1, number_list);
        }
        current_sum += q_list[i];
        if (current_sum > global_maximum) global_maximum = current_sum;
        if (current_sum < 0) current_sum = 0;
    }
    
    return global_maximum;
}

int main(void) {
    // number_list: true if not prime, false if prime
    bool *number_list = new bool[1000000]();
    number_list[0] = true;
    
    sieve(1000000, number_list);
    
    int *q_list = new int[1000000]();
    bool *computed = new bool[1000000]();
    int count = 1;
    
    while (1) {
        int L, U;
        cin >> L >> U;
        
        if (L == -1 && U == -1) break;
        
        int totient_max = largest_range(L, U, q_list, number_list, computed);
        cout << count++ << ". " << totient_max << "\n";
    }
    
    delete[] number_list;
    delete[] q_list;
    delete[] computed;
    
    return 0;
}
