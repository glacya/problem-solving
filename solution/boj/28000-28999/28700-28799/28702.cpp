// BOJ 28702 - FizzBuzz
// 난이도: Bronze I
// 푼 날짜: 2023-08-13
// https://www.acmicpc.net/problem/28702

#include <iostream>
#include <vector>
#include <string>

using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int value = 0;
    for (int i = 0; i < 3; i++) {
        string s;
        cin >> s;
        
        if (s != "Fizz" && s != "Buzz" && s != "FizzBuzz") {
            value = stoi(s);
        }
        value++;
    }
    
    if (value % 5 == 0) {
        if (value % 3 == 0) {
            cout << "FizzBuzz";
        }
        else {
            cout << "Buzz";
        }
    }
    else {
        if (value % 3 == 0) {
            cout << "Fizz";
        }
        else {
            cout << value;
        }
    }
    
    return 0;
}
