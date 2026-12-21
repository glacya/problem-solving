// BOJ 19585 - 전설
// 난이도: Platinum III
// 푼 날짜: 2023-11-25
// https://www.acmicpc.net/problem/19585

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll total_keys = 0.0;

class Node {
public:
    map<char, Node *> next;
    bool has_value = false;
    // int count = 0;
    // int sole_next = -1;
    
    Node() {}
    
    void insert(string &s, int index) {
        // cout << "insert(" << s << ", " << index << ")\n";
        if (index == s.size()) {
            this->has_value = true;
            return;
        }
        // else if (index == s.size()) return;
        
        char c = s[index];
        if (this->next.find(c) == this->next.end()) {
            this->next[c] = new Node;
        }
        
        this->next[c]->insert(s, index + 1);
    }
    
    void rev_insert(string &s, int index) {
        if (index < 0) {
            this->has_value = true;
            return;
        }
        // else if (index < 0) return;
        
        char c = s[index];
        if (this->next.find(c) == this->next.end()) {
            this->next[c] = new Node;
        }
        
        this->next[c]->rev_insert(s, index - 1);
    }
    
    void dealloc() {
        for (auto p: this->next) {
            p.second->dealloc();
        }
        
        delete this;
    }
    
    void print(int depth) {
        cout << "Depth " << depth << ": ";
        if (this->has_value) cout << " has value:\n";
        if (this->next.empty()) return;
        
        cout << "Children: ";
        for (auto p: this->next) {
            cout << p.first << " ";
        }
        cout << "\n";
        
        for (auto p: this->next) {
            if (p.second) p.second->print(depth + 1);
        }
    }
};

int main() {
    fastio;
    
    int c, n;
    cin >> c >> n;
    
    Node *color_trie = new Node;
    Node *name_trie = new Node;
    
    for (int i = 0; i < c; i++) {
        string s;
        cin >> s;
        
        color_trie->insert(s, 0);
    }
    
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        
        name_trie->rev_insert(s, s.size() - 1);
    }
    
    int q;
    cin >> q;
    
    // color_trie->print(0);
    // name_trie->print(0);
    
    for (int i = 0; i < q; i++) {
        Node *color_node = color_trie;
        Node *name_node = name_trie;
        
        string s;
        cin >> s;
        
        int x = s.size();
        bool succ = false;
        vector<bool> value_at(x);
        
        for (int j = 0; j < x; j++) {
            if (color_node->has_value) {
                value_at[j] = true;
                // cout << "True at " << j << "\n";
            }
            
            if (color_node->next.find(s[j]) != color_node->next.end()) {
                color_node = color_node->next[s[j]];
            }
            else break;
        }
        
        for (int j = x - 1; j >= 0; j--) {
            if (name_node->has_value) {
                // cout << "Meet true at " << j << "\n";
                if (value_at[j + 1]) {
                    succ = true;
                    break;
                }
            }
            
            if (name_node->next.find(s[j]) != name_node->next.end()) {
                name_node = name_node->next[s[j]];
            }
            else break;
        }
        
        cout << (succ ? "Yes\n" : "No\n");
    }
    
    color_trie->dealloc();
    name_trie->dealloc();
}
