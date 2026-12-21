// BOJ 28421 - 곱하기와 쿼리
// 난이도: Gold V
// 푼 날짜: 2023-08-17
// https://www.acmicpc.net/problem/28421

#include <bits/stdc++.h>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N, Q;
    cin >> N >> Q;
    
    vector<int> nums(10001);
    vector<int> seq(N);
    
    for (int i = 0; i < N; i++) {
        int x;
        cin >> x;
        
        nums[x]++;
        seq[i] = x;
    }
    
    while (Q--) {
        int a, x;
        cin >> a >> x;
        
        if (a == 1) {
            if (x == 0) {
                cout << ((nums[0] > 0 && N > 1) ? "1\n" : "0\n");
            }
            else {
                bool end = false;
                for (int i = 1; i < 10001 && !end; i++) {
                    if (nums[i] > 0) {
                        nums[i]--;
                        
                        if (x % i == 0 && (x / i) < 10001 && nums[x / i] > 0) {
                            end = true;
                        }
                        nums[i]++;
                    }
                }
                
                cout << (end ? "1\n" : "0\n");
            }
        }
        else {
            nums[seq[x - 1]]--;
            seq[x - 1] = 0;
            nums[0]++;
        }
    }

    return 0;
}
