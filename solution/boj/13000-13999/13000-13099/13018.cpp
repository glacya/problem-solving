// BOJ 13018 - 특이한 수열
// 난이도: Gold IV
// 푼 날짜: 2023-08-11
// https://www.acmicpc.net/problem/13018

#include <iostream>
#include <vector>

using namespace std;

int main()
{
    int n, k;
    cin >> n >> k;
    
    vector<int> seq(n);
    
    for (int i = 0; i < n; i++) {
        seq[i] = i + 1;
    }
    
    if (n == k) {
        cout << "Impossible";
        return 0;
    }
    
    int index = n - 2;
    int alter_count = n - 1 - k;
    
    if (alter_count % 2) {
        int temp = seq[0];
        seq[0] = seq[1];
        seq[1] = temp;
        alter_count--;
    }
    
    while (alter_count > 0) {
        int temp = seq[index];
        seq[index] = seq[index + 1];
        seq[index + 1] = temp;
        alter_count -= 2;
        index -= 2;
    }
    
    for (int x: seq) {
        cout << x << " ";
    }

    return 0;
}
