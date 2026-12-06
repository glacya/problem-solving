// BOJ 2470 - 두 용액
// 난이도: Gold V
// 푼 날짜: 2023-10-01
// https://www.acmicpc.net/problem/2470

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> arr(n);
    
    for (int i = 0; i < n; i++) cin >> arr[i];
    
    sort(arr.begin(), arr.end());
    
    int ls = -1e9 - 1;
    int rs = -1e9 - 1;
    
    int left = 0;
    int right = n - 1;
    
    while (left < right) {
        int mix = arr[left] + arr[right];
        
        if (abs(ls + rs) > abs(mix)) {
            ls = arr[left];
            rs = arr[right];
        }
        
        if (mix < 0) left++;
        else right--;
    }
    
    cout << ls << " " << rs;
}
