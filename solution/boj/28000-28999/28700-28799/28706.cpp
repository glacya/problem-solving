// BOJ 28706 - 럭키 세븐
// 난이도: Gold V
// 푼 날짜: 2023-08-13
// https://www.acmicpc.net/problem/28706

#include <iostream>
#include <vector>
#include <string>

using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int T;
    cin >> T;
    
    while (T--) {
        int N;
        cin >> N;
        
        char op1, op2;
        int v1, v2;
        
        vector<bool> nums(7);
        
        nums[1] = true;
        
        while (N--) {
            vector<bool> next(7);
            cin >> op1 >> v1 >> op2 >> v2;
            for (int i = 0; i < 7; i++) {
                if (nums[i]) {
                    if (op1 == '+') {
                        int rem = (i + v1) % 7;
                        next[rem] = true;
                    }
                    else {
                        int rem = (i * v1) % 7;
                        next[rem] = true;
                    }
                    
                    if (op2 == '+') {
                        int rem = (i + v2) % 7;
                        next[rem] = true;
                    }
                    else {
                        int rem = (i * v2) % 7;
                        next[rem] = true;
                    }
                }
            }
            nums = next;
        }
        
        if (nums[0]) {
            cout << "LUCKY\n";
        }
        else {
            cout << "UNLUCKY\n";
        }
    }

    return 0;
}
