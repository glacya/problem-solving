// BOJ 28432 - 끝말잇기
// 난이도: Silver V
// 푼 날짜: 2023-08-06
// https://www.acmicpc.net/problem/28432

#include <iostream>
#include <vector>
#include <unordered_set>
#include <string>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N, M;
    cin >> N;
    
    unordered_set<string> record;
    vector<string> re(N);

    int qi = 0;
    for (int i = 0; i < N; i++) {
        string s;
        cin >> s;
        
        if (s == string("?")) {
            qi=i;
        }
        record.insert(s);
        re[i] = s;
    }
    
    cin >> M;
    
    string ans;
    while (M--) {
        string s;
        cin >> s;
        
        if (record.find(s) == record.end()) {
            if ((qi == 0 || re[qi - 1].back() == s.front()) && (qi == N - 1 || re[qi + 1].front() == s.back())) {
                ans = s;
            }
        }
    }
    cout << ans;

    return 0;
}
