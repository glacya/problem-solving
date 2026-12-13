// BOJ 12767 - Ceiling Function
// 난이도: Gold I
// 푼 날짜: 2023-05-25
// https://www.acmicpc.net/problem/12767

#include <iostream>
#include <vector>

using namespace std;

class Node {
public:
    int value = 0;
    Node *left = NULL;
    int left_size = 0;
    Node *right = NULL;
    int right_size = 0;
    
    Node() {}
    Node(int v) {
        this->value = v;
    }
};

bool identical_tree(Node *n1, Node *n2) {
    if (n1 == NULL || n2 == NULL) {
        return n1 == n2;
    }
    
    if (n1->left_size != n2->left_size || n1->right_size != n2->right_size) {
        return false;
    }
    else {
        return identical_tree(n1->left, n2->left) && identical_tree(n1->right, n2->right);
    }
}

void dealloc_tree(Node *node) {
    if (node == NULL) return;
    
    dealloc_tree(node->left);
    dealloc_tree(node->right);
    
    delete node;
    return;
}

void insert_element(Node *current, Node *new_node) {
    if (current == NULL) {
        current = new_node;
        return;
    }
    
    if (current->value > new_node->value) {
        current->left_size++;
        if (current->left == NULL) {
            current->left = new_node;
        }
        else {
            insert_element(current->left, new_node);
        }
    }
    else if (current->value < new_node->value) {
        current->right_size++;
        if (current->right == NULL) {
            current->right = new_node;
        }
        else {
            insert_element(current->right, new_node);
        }
    }
    return;
}

void show(Node *t) {
    if (t == NULL) return;
    
    cout << t->value << ": Left = " << t->left_size << ", Right = " << t->right_size << "\n";
    
    show(t->left);
    show(t->right);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int n, k;
    cin >> n >> k;
    vector<Node *> trees;
    
    for (int i = 0; i < n; i++) {
        Node *t = NULL;
        for (int j = 0; j < k; j++) {
            int x;
            cin >> x;
            
            Node *new_node = new Node;
            *new_node = Node(x);
            
            if (t == NULL) {
                t = new_node;
            }
            else {
                insert_element(t, new_node);
            }
        }
        
        // show(t);
        // cout << "\n";
        
        bool shape_exists = false;
        for (Node *extree: trees) {
            if (identical_tree(extree, t)) {
                shape_exists = true;
                dealloc_tree(t);
                break;
            }
        }
        
        if (!shape_exists) {
            trees.push_back(t);
        }
    }
    
    cout << trees.size();

    return 0;
}
