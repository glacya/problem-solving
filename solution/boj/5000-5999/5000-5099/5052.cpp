// BOJ 5052 - 전화번호 목록
// 난이도: Gold IV
// 푼 날짜: 2023-12-04
// https://www.acmicpc.net/problem/5052

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

class Node {
public:
    map<char, Node *> next;
    bool has_entry;
    
    Node() {
        this->has_entry = false;
    }
    
    bool insert(string &s, int index) {
        if (index == s.size()) {
            this->has_entry = true;
            
            return this->next.empty();
            // return true;
        }
        
        if (this->has_entry) return false;
        
        if (this->next.find(s[index]) == this->next.end()) {
            this->next[s[index]] = new Node;
        }
        
        return this->next[s[index]]->insert(s, index + 1);
    }
    
    void dealloc() {
        for (auto p: this->next) {
            if (p.second) p.second->dealloc();
        }
        
        delete this;
    }
};

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        Node *trie = new Node;
        bool succ = true;
        for (int i = 0; i < n; i++) {
            string s;
            cin >> s;
            
            if (succ && !trie->insert(s, 0)) {
                succ = false;
            }
        }
        
        trie->dealloc();
        
        cout << (succ ? "YES\n": "NO\n");
    }
}
