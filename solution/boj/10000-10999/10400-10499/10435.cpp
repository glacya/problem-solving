// BOJ 10435 - 만칼라
// 난이도: Gold I
// 푼 날짜: 2023-07-11
// https://www.acmicpc.net/problem/10435

#include <iostream>
#include <vector>

using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int t;
    cin >> t;
    
    vector<vector<int>> beads = {{}, {1}};
    
    while (t--) {
        int tc;
        ll n;
        cin >> tc >> n;
        
        cout << tc << " ";
        
        while (n >= beads.size()) {
            vector<int> &prev_beads = beads.back();
            
            bool has_zero = false;
            for (int i = 0; i < prev_beads.size(); i++) {
                if (prev_beads[i] == 0) {
                    vector<int> new_beads(prev_beads);
                    
                    new_beads[i] = i + 1;
                    has_zero = true;
                    
                    for (int j = 0; j < i; j++) {
                        new_beads[j]--;
                    }
                    beads.push_back(new_beads);
                    
                    break;
                }   
            }
            
            if (!has_zero) {
                vector<int> new_beads(prev_beads);
                
                for (int i = 0; i < prev_beads.size(); i++) {
                    new_beads[i]--;
                }
                
                new_beads.push_back(new_beads.size() + 1);
                beads.push_back(new_beads);
            }
        }
        
        cout << beads[n].size();
        for (int i = 0; i < beads[n].size(); i++) {
            if (i % 10 == 0) cout << "\n";
            cout << beads[n][i] << " ";
        }
        cout << "\n";
    }
    

    return 0;
}
