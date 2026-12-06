// BOJ 4066 - And Now, a Remainder from Our Sponsor
// 난이도: Gold III
// 푼 날짜: 2023-10-15
// https://www.acmicpc.net/problem/4066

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
        int n;
        cin >> n;
        
        vector<int> mods(4);
        
        for (int i = 0; i < 4; i++) cin >> mods[i];
        
        vector<string> encoded(n);
        
        for (int i = 0; i < n; i++) {
            string s;
            cin >> s;
            
            if (s.size() < 8) {
                s = string(8 - s.size(), '0') + s;
                
                assert(s.size() == 8);
            }
            
            encoded[i] = s;
        }
        
        for (int i = 0; i < n; i++) {
            vector<int> rems(4);
            
            for (int j = 0; j < 4; j++) {
                rems[j] = stoi(encoded[i].substr(2 * j, 2));
            }
            
            for (int j = 0; j < 19683; j++) {
                int d1 = j / 729;
                int d2 = (j % 729) / 27;
                int d3 = j % 27;
                
                int v = (d1 + 1) * 10000 + (d2 + 1) * 100 + (d3 + 1);
                
                bool succ = true;
                for (int k = 0; k < 4; k++) {
                    if (v % mods[k] != rems[k]) {
                        succ = false;
                        break;
                    }
                }
                
                if (succ) {
                    string decoded;
                    
                    stack<char> st;
                    
                    st.push((d1 + 1 == 27) ? ' ' : (d1 + 'A'));
                    st.push((d2 + 1 == 27) ? ' ' : (d2 + 'A'));
                    st.push((d3 + 1 == 27) ? ' ' : (d3 + 'A'));
                    
                    if (i == n - 1) {
                        while (st.top() == ' ') {
                            st.pop();
                        }
                    }
                    
                    while (!st.empty()) {
                        decoded = string(1, st.top()) + decoded;
                        st.pop();
                    }
                    
                    cout << decoded;
                }
            }
        }
        
        cout << "\n";
    }
}
