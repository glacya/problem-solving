// BOJ 22775 - Trees
// 난이도: Gold III
// 푼 날짜: 2023-10-14
// https://www.acmicpc.net/problem/22775

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Node {
public:
    int value = -1;
    Node *left = NULL;
    Node *right = NULL;
};

void parse(string &s, int &index, Node *node) {
    Node *left = NULL;
    Node *right = NULL;
    
    bool on_left = true;
    while (index < s.size()) {
        if (s[index] == '(') {
            Node *new_node = new Node;
            index++;
            parse(s, index, new_node);
            
            if (on_left) {
                left = new_node;
            }
            else {
                right = new_node;
            }
        }
        else if (s[index] == ')') {
            index++;
            break;
        }
        else {
            index++;
            on_left = false;
        }
    }
    
    node->left = left;
    node->right = right;
}

void inorder(int &index, Node *node) {
    if (node == NULL) return;
    
    inorder(index, node->left);
    node->value = index++;
    inorder(index, node->right);
}

void preorder(Node *node) {
    if (node == NULL) return;
    
    cout << node->value << " ";
    preorder(node->left);
    preorder(node->right);
}

void dealloc(Node *node) {
    if (node == NULL) return;
    
    dealloc(node->left);
    dealloc(node->right);
    delete node;
}

int main() {
    fastio;
    
    while (1) {
        string s;
        cin >> s;
        
        if (s == "()") break;
        
        s = s.substr(1, s.size() - 2);
        
        Node *root = new Node;
        
        int index = 0;
        parse(s, index, root);
        
        index = 1;
        inorder(index, root);
        preorder(root);
        dealloc(root);
        
        cout << "\n";
    }
}
