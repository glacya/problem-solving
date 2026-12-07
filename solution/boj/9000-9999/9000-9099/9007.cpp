// BOJ 9007 - 카누 선수
// 난이도: Gold II
// 푼 날짜: 2023-10-22
// https://www.acmicpc.net/problem/9007

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int k, n;
        cin >> k >> n;
        
        vector<vector<int>> num(n, vector<int>(4));
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < n; j++) {
                cin >> num[j][i];
            }
        }
        
        vector<int> arr1(n * n);
        vector<int> arr2(n * n);
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                arr1[i * n + j] = num[i][0] + num[j][1];
                arr2[i * n + j] = num[i][2] + num[j][3];
            }
        }
        
        sort(arr1.begin(), arr1.end());
        sort(arr2.begin(), arr2.end());
        
        int left = 0;
        int right = n * n - 1;
        
        int optimal = -1e9;
        
        while (left < n * n & right >= 0) {
            int value = arr1[left] + arr2[right];
            
            if (abs(k - optimal) > abs(k - value)) {
                optimal = value;
            }
            else if (abs(k - optimal) == abs(k - value) && value < optimal) {
                optimal = value;
            }
            
            if (value > k) right--;
            else left++;
        }
        
        cout << optimal << "\n";
    }
}
