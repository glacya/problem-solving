// BOJ 4257 - 프리오더 포스트오더
// 난이도: Gold II
// 푼 날짜: 2023-07-08
// https://www.acmicpc.net/problem/4257

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
typedef long long ll;

vector<vector<ll>> c(21, vector<ll>(21));

ll comb(ll n, ll r) {
    ll rm = min(n - r, r);
    
    if (rm == 0) {
        return 1;
    }
    
    if (c[n][rm] > 0) return c[n][rm];
    
    return c[n][rm] = comb(n - 1, rm - 1) + comb(n - 1, rm);
}

void make_tree(vector<vector<int>> &tree, string pre, string post) {
    int pre_index = 1;
    int post_index = 0;
    
    if (pre.size() < 2) return;
    
    while (pre_index < pre.size()) {
        int sub_length = 1;
        while (post[post_index] != pre[pre_index]) {
            sub_length++;
            post_index++;
        } 
    
        tree[pre[0] - 'a'].push_back(pre[pre_index] - 'a');
        
        make_tree(tree, pre.substr(pre_index, sub_length), post.substr(post_index - sub_length + 1, sub_length));
        
        post_index++;
        pre_index += sub_length;
    }
}

ll calculate_case(vector<vector<int>> &tree, int index, int m) {
    ll cases = 1;
    
    for (int children: tree[index]) {
        cases *= calculate_case(tree, children, m);
    }
    
    return cases * comb((ll) m, (ll) tree[index].size());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    while (1) {
        int m;
        cin >> m;
        
        if (m == 0) break;
        
        vector<vector<int>> tree(26);
        
        string pre, post;
        cin >> pre >> post;
        
        int root_index = (int) (pre[0] - 'a');
        make_tree(tree, pre, post);
        
        cout << calculate_case(tree, root_index, m) << "\n";
    }
    
    return 0;
}
