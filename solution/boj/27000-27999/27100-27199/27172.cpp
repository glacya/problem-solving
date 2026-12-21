// BOJ 27172 - 수 나누기 게임
// 난이도: Gold IV
// 푼 날짜: 2023-09-04
// https://www.acmicpc.net/problem/27172

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    int n;
    cin >> n;
    
    vector<int> score(1000001);
    vector<int> index(1000001, -1);
    vector<int> nums(n);
    
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
        index[nums[i]] = i;
    }
    
    vector<int> origin(nums);
    
    sort(nums.begin(), nums.end());
    int max_elem = nums.back();
    
    for (int i = 0; i < n; i++) {
        for (int j = 2; nums[i] * j <= max_elem; j++) {
            if (index[nums[i] * j] >= 0) {
                score[nums[i] * j]--;
                score[nums[i]]++;
            }
        }
    }
    
    for (int i = 0; i < n; i++) {
        cout << score[origin[i]] << " ";
    }
}
