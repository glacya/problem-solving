// BOJ 2467 - 용액
// 난이도: Gold V
// 푼 날짜: 2023-09-08
// https://www.acmicpc.net/problem/2467

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    int n;
    cin >> n;
    
    vector<int> arr(n);
    
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    int left = 0;
    int right = n - 1;
    
    int lv = -1e9;
    int rv = -1e9;
    
    while (left < right) {
        int comp = arr[left] + arr[right];
        if (abs(lv + rv) > abs(comp)) {
            lv = arr[left];
            rv = arr[right];
        }
        
        if (comp < 0) {
            left++;
        }
        else {
            right--;
        }
    }
    cout << lv << " " << rv;
}
