// BOJ 28703 - Double It
// 난이도: Gold III
// 푼 날짜: 2023-08-13
// https://www.acmicpc.net/problem/28703

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N;
    cin >> N;
    
    vector<ll> arr(N);
    
    ll maximum = 0;
    for (int i = 0; i < N; i++) {
        cin >> arr[i];
        
        maximum = max(maximum, arr[i]);
    }
    
    for (int i = 0; i < N; i++) {
        while (2 * arr[i] < maximum) {
            arr[i] *= 2;
        }
    }
    
    sort(arr.begin(), arr.end());
    
    vector<ll> extended(N);
    ll diff = arr[N - 1] - arr[0];
    
    for (int i = 0; i < N - 1; i++) {
        extended[i] = arr[i] * 2;
        diff = min(diff, extended[i] - arr[i + 1]);
    }
    
    cout << diff;
    
    return 0;
}
