// BOJ 4933 - 뉴턴의 사과
// 난이도: Gold II
// 푼 날짜: 2023-07-01
// https://www.acmicpc.net/problem/4933

#include <iostream>
#include <vector>
#include <string>
#include <stack>

using namespace std;

class Node {
  public:
    string name;
    Node *left = NULL;
    Node *right = NULL;
    
    Node() {}
    Node(string s) {
        this->name = s;
    }
};

void make_tree(Node *tree, stack<string> &st) {
    if (st.empty()) return;
    
    string right = st.top();
    st.pop();
    
    if (right != string("nil")) {
        Node *right_node = new Node(right);
        tree->right = right_node;
        make_tree(tree->right, st);
    }
    
    string left = st.top();
    st.pop();
    
    if (left != string("nil")) {
        Node *left_node = new Node(left);
        tree->left = left_node;
        make_tree(tree->left, st);
    }
}

void dealloc(Node *tree) {
    if (tree == NULL) return;
    
    dealloc(tree->left);
    dealloc(tree->right);
    
    delete tree;
}

bool is_equivalent(Node *t1, Node *t2) {
    if (t1 == NULL || t2 == NULL) return t1 == t2;
    
    if (t1->name == t2->name) {
        bool b1 = is_equivalent(t1->left, t2->left) && is_equivalent(t1->right, t2->right);
        bool b2 = is_equivalent(t1->left, t2->right) && is_equivalent(t1->right, t2->left);
        
        return b1 || b2;
    }
    
    return false;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int t;
    cin >> t;
    
    for (int z = 0; z < t; z++) {
        stack<string> st1, st2;
        
        while (1) {
            string input;
            cin >> input;
            
            if (input == string("end")) break;
            st1.push(input);
        }
        
        while (1) {
            string input;
            cin >> input;
            
            if (input == string("end")) break;
            st2.push(input);
        }
        
        Node *r1 = new Node(st1.top());
        st1.pop();
        
        Node *r2 = new Node(st2.top());
        st2.pop();
        
        make_tree(r1, st1);
        make_tree(r2, st2);

        if (is_equivalent(r1, r2)) {
            cout << "true\n";
        }
        else {
            cout << "false\n";
        }
        
        dealloc(r1);
        dealloc(r2);
    }

    return 0;
}
