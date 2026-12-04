// BOJ 22343 - 괄호의 값 비교
// 난이도: Gold II
// 푼 날짜: 2023-07-14
// https://www.acmicpc.net/problem/22343

#include <iostream>
#include <vector>
#include <string>
#include <stack>

using namespace std;

class Number {
public:
    vector<int> digits;
    
    Number() {}
    Number(vector<int> &d) {
        this->digits = d;
    }
};

void parse_string(string &s, Number &num) {
    int level = 0;
    unsigned int index = 0;
    while (index < s.size()) {
        if (s[index] == '(') {
            if (s[index + 1] == ')') {
                num.digits[level + 1]++;
                index += 2;
            }
            else {
                level++;
                index++;
            }
        }
        else {
            level--;
            index++;
        }
    }
    
    for (int i = 0; i < num.digits.size() - 1; i++) {
        num.digits[i + 1] += num.digits[i] / 2;
        num.digits[i] %= 2;
    }
}

void compare(Number &n1, Number &n2) {
    for (int i = n1.digits.size() - 1; i >= 0; i--) {
        if (n1.digits[i] < n2.digits[i]) {
            cout << "<\n";
            return;
        }
        else if (n1.digits[i] > n2.digits[i]) {
            cout << ">\n";
            return;
        }
    }
    cout << "=\n";
    return;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int t;
    cin >> t;
    
    while (t--) {
        string A, B;
        cin >> A >> B;
        
        int i1 = 0;
        int i2 = 0;
        
        int m = max(A.size(), B.size());
        vector<int> va(m);
        vector<int> vb(m);
        Number n1(va), n2(vb);
        
        parse_string(A, n1);
        parse_string(B, n2);
        
        compare(n1, n2);
    }

    return 0;
}
