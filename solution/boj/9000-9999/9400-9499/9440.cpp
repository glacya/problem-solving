// BOJ 9440 - 숫자 더하기
// 난이도: Silver II
// 푼 날짜: 2023-07-17
// https://www.acmicpc.net/problem/9440

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int get_int(vector<int> &n) {
    int total = 0;
    int weight = 1;
    
    for (int i = (int) n.size() - 1; i >= 0; i--) {
        total += weight * n[i];
        weight *= 10;
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    while (1) {
        int N;
        cin >> N;
        
        if (N == 0) break;
        
        vector<int> nums(N);
        for (int i = 0; i < N; i++) {
            cin >> nums[i];
        }
        
        sort(nums.begin(), nums.end());
        
        vector<vector<int>> n(2);
        
        int first_digit = 2;
        int index = 0;
        for (int i = 0; i < N; i++) {
            
            for (int j = 0; j < N; j++) {
                if (first_digit == 0) {
                    if (nums[j] >= 0) {
                        n[index].push_back(nums[j]);
                        nums[j] = -1;
                        break;
                    }
                }
                else {
                    if (nums[j] > 0) {
                        n[index].push_back(nums[j]);
                        nums[j] = -1;
                        first_digit--;
                        break;
                    }
                }
            }
            
            index = (index == 0) ? 1 : 0;
        }
        
        int n1 = get_int(n[0]);
        int n2 = get_int(n[1]);
        
        cout << n1 + n2 << "\n";
    }
    

    return 0;
}
