// BOJ 10184 - Coupon2
// 난이도: Silver IV
// 푼 날짜: 2023-05-27
// https://www.acmicpc.net/problem/10184

#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int t;
    cin >> t;
    
    for (int z = 0; z < t; z++) {
        int p, c;
        cin >> p >> c;
        
        unordered_map<string, double> mercs;
        double total = 0.0;
        
        for (int i = 0; i < p; i++) {
            string s;
            double price;
            cin >> s >> price;
            
            mercs.insert(make_pair(s, price));
            total += price;
        }
        
        bool invalid = false;
        vector<string> inv_names;
        
        for (int i = 0; i < c; i++) {
            string s;
            double disc;
            cin >> s >> disc;
            
            if (mercs.find(s) == mercs.end()) {
                invalid = true;
                inv_names.push_back(s);
            }
            else {
                total -= mercs[s] * disc;
            }
        }
        
        cout << fixed;
        cout.precision(2);
        cout << total << "\n";
        
        if (invalid) {
            cout << "INVALID COUPONS\n";
            for (string st: inv_names) {
                cout << st << "\n";
            }
        }
    }

    return 0;
}
