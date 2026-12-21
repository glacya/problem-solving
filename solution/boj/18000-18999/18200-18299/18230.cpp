// BOJ 18230 - 2xN 예쁜 타일링
// 난이도: Silver I
// 푼 날짜: 2023-06-14
// https://www.acmicpc.net/problem/18230

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n, a, b;
    cin >> n >> a >> b;
    
    vector<int> as(a);
    vector<int> bs(b);
    
    for (int i = 0; i < a; i++) {
        cin >> as[i];
    }
    
    for (int i = 0; i < b; i++) {
        cin >> bs[i];
    }
    
    sort(as.begin(), as.end(), std::greater<int>());
    sort(bs.begin(), bs.end(), std::greater<int>());
    
    int ai = 0;
    int bi = 0;
    
    int tiles = 0;
    int pretty = 0;
    while (tiles < n) {
        if ((n - tiles) % 2) {
            pretty += as[ai++];
            tiles++;
        }
        else {
            tiles += 2;
            if (a - ai > 1) {
                if (bi < b) {
                    if (as[ai] + as[ai + 1] <= bs[bi]) {
                        pretty += bs[bi++];
                    }
                    else {
                        pretty += as[ai] + as[ai + 1];
                        ai += 2;
                    }
                }
                else {
                    pretty += as[ai] + as[ai + 1];
                    ai += 2;
                }
            }
            else {
                pretty += bs[bi++];
            }
        }
    }
    
    cout << pretty;

    return 0;
}
