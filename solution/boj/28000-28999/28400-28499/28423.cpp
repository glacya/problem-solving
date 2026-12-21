// BOJ 28423 - 게임
// 난이도: Gold IV
// 푼 날짜: 2023-08-17
// https://www.acmicpc.net/problem/28423

#include <bits/stdc++.h>

using namespace std;

int f(int x) {
    int sum = 0;
    int product = 1;
    
    while (x) {
        sum += x % 10;
        product *= x % 10;
        
        x /= 10;
    }
    
    int zero_block = 1;
    while (zero_block <= product) {
        zero_block *= 10;
    }
    
    if (product == 0) {
        zero_block = 10;
    }
    
    int result = sum * zero_block + product;
    
    if (result > 100000) {
        return -1;
    }
    return result;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int L, R;
    cin >> L >> R;
    
    vector<int> kind(100001, 2);
    
    int result = 0;
    for (int i = L; i <= R; i++) {
        // cout << "----- Index " << i << " -----\n";
        int value = i;
        if (kind[i] != 2) {
            result += kind[i];
            // cout << "Number " << i << " is marked as " << kind[i] << "\n";
            continue;
        }
        
        kind[i] = 0;
        while (1) {
            int next = f(value);
            // cout << "  Checking " << next << "\n";
            if (next == value) {
                int index = i;
                while (index != value) {
                    kind[index] = 1;
                    // cout << "  Marking " << index << " as 1\n";
                    index = f(index);
                }
                kind[index] = 1;
                // cout << "Found endpoint at " << next << "\n";
                break;
            }
            else if (next == -1) {
                int index = i;
                while (index != -1) {
                    kind[index] = -1;
                    // cout << "  Marking " << index << " as -1\n";
                    index = f(index);
                }
                // kind[index] = -1;
                // cout << "Exceeded limit, ending\n";
                break;
            }
            else if (kind[next] != 2) {
                int index = i;
                while (index != next) {
                    kind[index] = kind[next];
                    // cout << "  Marking " << index << " as " << kind[next] << "\n";
                    index = f(index);
                }
                kind[index] = kind[next];
                // cout << "Found existing trace of " << kind[next] << " at " << next << "\n";
                break;
            }
            
            kind[next] = 0;
            
            value = next;
        }
        result += kind[i];
        
    }
    cout << result;

    return 0;
}
