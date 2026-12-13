// BOJ 12003 - Diamond Collector (Silver)
// 난이도: Gold I
// 푼 날짜: 2023-05-10
// https://www.acmicpc.net/problem/12003

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;
typedef pair<int, int> pi;

int main() {
    int n, k;
    cin >> n >> k;
    
    vector<int> d(n);
    vector<int> maxd(n);
    vector<int> rightint(n);
    
    for (int i = 0; i < n; i++) {
        cin >> d[i];
    }
    
    sort(d.begin(), d.end());
    
    for (int i = 0; i < n; i++) {
        auto it = lower_bound(d.begin(), d.end(), d[i] + k + 1);
        maxd[i] = distance(d.begin(), it) - i;
    }
    
    int rmax = 0;
    for (int i = n - 1; i >= 0; i--) {
        rightint[i] = max(rmax, maxd[i]);
        rmax = rightint[i];
    }
    
    int casemax = 0;
    for (int i = 0; i < n; i++) {
        int maxindex = i + maxd[i];
        casemax = max(casemax, ((maxindex >= n) ? 0 : rightint[maxindex]) + maxd[i]);
    }
    
    cout << casemax;
    
    
    return 0;
}
