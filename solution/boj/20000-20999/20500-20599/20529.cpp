// BOJ 20529 - 가장 가까운 세 사람의 심리적 거리
// 난이도: Silver I
// 푼 날짜: 2023-06-07
// https://www.acmicpc.net/problem/20529

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int dist(string s, string t) {
    int distance = 0;
    for (int i = 0; i < 4; i++) {
        if (s[i] != t[i]) distance++;
    }
    return distance;
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin >> t;
    
    for (int i = 0; i < t; i++) {
        int n;
        cin >> n;
        
        vector<string> mbti(n);
        for (int j = 0; j < n; j++) {
            cin >> mbti[j];
        }
        
        if (n > 32) {
            cout << "0\n";
            continue;
        }
        sort(mbti.begin(), mbti.end());
        
        int minimum = 0x7fffffff;
        
        for (int n1 = 0; n1 < n - 2; n1++) {
            for (int n2 = n1 + 1; n2 < n - 1; n2++) {
                for (int n3 = n2 + 1; n3 < n; n3++) {
                    int dist_sum = 0;
                    dist_sum += dist(mbti[n1], mbti[n2]);
                    dist_sum += dist(mbti[n2], mbti[n3]);
                    dist_sum += dist(mbti[n1], mbti[n3]);
                    minimum = min(minimum, dist_sum);
                }
            }
        }
        
        cout << minimum << "\n";
    }

    return 0;
}
