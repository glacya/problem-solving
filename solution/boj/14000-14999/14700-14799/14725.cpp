// BOJ 14725 - 개미굴
// 난이도: Gold III
// 푼 날짜: 2023-06-19
// https://www.acmicpc.net/problem/14725

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

using namespace std;

class Node {
public:
    string food;
    map<string, Node *> children;
    
    Node() {}
    Node(string f) {
        this->food = f;
        this->children = map<string, Node *>();
    }
};

void insert(Node *node, vector<string> &foods, int index) {
    if (node == NULL) return;
    if (index == foods.size()) return;
    
    if (node->children.find(foods[index]) == node->children.end()) {
        node->children[foods[index]] = new Node(foods[index]);
    }
    
    Node *next = node->children[foods[index]];
    
    insert(next, foods, index + 1);
}

void dealloc(Node *root) {
    if (root == NULL) return;
    
    if (root->children.empty()) {
        delete root;
        return;
    }
    
    for (auto p: root->children) {
        dealloc(p.second);
    }
}

void draw(Node *node, string &indent) {
    if (node == NULL) return;
    
    for (auto p: node->children) {
        cout << indent << p.first << "\n";
        string new_indent(indent);
        new_indent += "--";
        draw(p.second, new_indent);
    }
}

int main()
{
    int N;
    cin >> N;
    
    Node *root = new Node("asdf");
    
    for (int i = 0; i < N; i++) {
        int K;
        cin >> K;
        
        vector<string> fs(K);
        for (int j = 0; j < K; j++) {
            cin >> fs[j];
        }
        insert(root, fs, 0);
    }
    
    string es = "";
    draw(root, es);
    
    dealloc(root);

    return 0;
}
