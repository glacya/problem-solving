// BOJ 27489 - Matching Numbers
// 난이도: Gold II
// 푼 날짜: 2023-08-05
// https://www.acmicpc.net/problem/27489

#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        if (n % 2 == 0) {
            cout << "No\n";
            continue;
        }
        
        cout << "Yes\n";
        int first_sum = (3 * n + 3) / 2;
        int second_sum = first_sum + 1;
        
        for (int i = 1; i <= n / 2 + 1; i++) {
            int x = i;
            int y = first_sum - i;
            first_sum += 2;
            
            cout << x << " " << y << "\n";
        }
        
        for (int i = n / 2 + 2; i <= n; i++) {
            int x = i;
            int y = second_sum - i;
            second_sum += 2;
            
            cout << x << " " << y << "\n";
        }
    }

    return 0;
}
