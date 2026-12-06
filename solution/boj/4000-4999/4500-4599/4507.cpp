// BOJ 4507 - 단어와 주기율표
// 난이도: Gold II
// 푼 날짜: 2023-10-11
// https://www.acmicpc.net/problem/4507

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Node {
public:
    int last = -2;
    int elems = 1e7;
    int total = 1e9;
    
    Node() {}
    Node(int l, int e, int t) {
        this->last = l;
        this->elems = e;
        this->total = t;
    }
};

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        map<string, int> elem_map;
        vector<string> nto_elem(n + 1);
        
        for (int i = 1; i <= n; i++) {
            string s;
            cin >> s;
            
            nto_elem[i] = s;
            
            s[0] = s[0] - 'A' + 'a';
            elem_map[s] = i;
        }
        
        int m;
        cin >> m;
        
        while (m--) {
            string s;
            cin >> s;
            
            int len = s.size();
            // Last Index, Number of elements, Sum of element number
            // dp[i] = optimal solution, up to (i+1)-th index
            vector<Node> dp(len + 1);
            vector<bool> obvious(len + 1);
            dp[0] = Node(-1, 0, 0);
            
            for (int i = 1; i <= len; i++) {
                for (int j = 0; j < i; j++) {
                    if (dp[j].last == -2) continue;
                    
                    string sub = s.substr(j, i - j);
                    if (elem_map.find(sub) != elem_map.end()) {
                        int elem_num = elem_map[sub];
                        
                        if (dp[i].elems > dp[j].elems + 1) {
                            obvious[i] = obvious[j];
                            dp[i] = Node(j, dp[j].elems + 1, dp[j].total + elem_num);
                        }
                        else if (dp[i].elems == dp[j].elems + 1) {
                            if (dp[i].total > dp[j].total + elem_num) {
                                obvious[i] = obvious[j];
                                dp[i].total = dp[j].total + elem_num;
                            }
                            else if (dp[i].total == dp[j].total + elem_num) {
                                obvious[i] = true;
                            }
                        }
                    }
                }
                
                // cout << "dp[" << i << "] = " << dp[i].last << ", " << dp[i].elems << ", " << dp[i].total << "\n";
            }
            
            if (obvious[len] || dp[len].last == -2) cout << "Too Obvious\n";
            else {
                string ans;
                int index = len;
                
                while (dp[index].last >= 0) {
                    string part;
                    part = part + "]";
                    for (int i = index - 1; i >= dp[index].last; i--) {
                        part = string("") + s[i] + part;
                    }
                    part[0] = part[0] - 'a' + 'A';
                    part = "[" + part;
                    ans = part + ans;
                    index = dp[index].last;
                }
                
                cout << ans << "\n";
            }
        }
    }
}
