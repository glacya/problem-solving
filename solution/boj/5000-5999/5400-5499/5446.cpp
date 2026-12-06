// BOJ 5446 - 용량 부족
// 난이도: Platinum III
// 푼 날짜: 2023-12-04
// https://www.acmicpc.net/problem/5446

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

class Node {
public:
    map<char, Node *> next;
    bool has_entry[2];
    int value[2];
    
    Node() {
        this->has_entry[0] = false;
        this->has_entry[1] = false;
        this->value[0] = 0;
        this->value[1] = 0;
    }
    
    void insert(string &s, int index, int at) {
        if (index == s.size()) {
            this->has_entry[at] = true;
            return;
        }
        
        if (this->next.find(s[index]) == this->next.end()) {
            this->next[s[index]] = new Node;
        }
        
        this->next[s[index]]->insert(s, index + 1, at);
        this->value[at]++;
    }
    
    int traverse() {
        // cout << "traverse(" << s << "): " << this->value[0] << ", " << this->value[1] << "\n";
        
        if (this->value[0]) {
            if (this->value[1] || this->has_entry[1]) {
                int v = 0;
                if (this->has_entry[0]) v++;
                
                for (auto p: this->next) {
                    // v += p.second->traverse(s + p.first);
                    v += p.second->traverse();
                }
                // cout << s << " returned " << v << "\n";
                return v;
            }
            else return 1;
        }
        else {
            // cout << s << " returned " << (int) this->has_entry[0] << "\n";
            return (int) this->has_entry[0];
        }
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
        Node *trie = new Node;
        
        int n;
        cin >> n;
        
        for (int i = 0; i < n; i++) {
            string s;
            cin >> s;
            
            trie->insert(s, 0, 0);
        }
        
        int m;
        cin >> m;
        
        for (int i = 0; i < m; i++) {
            string s;
            cin >> s;
            
            trie->insert(s, 0, 1);
        }
        
        cout << trie->traverse() << "\n";
        
        trie->dealloc();
    }
}
