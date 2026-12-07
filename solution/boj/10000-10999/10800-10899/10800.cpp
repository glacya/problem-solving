// BOJ 10800 - 컬러볼
// 난이도: Gold II
// 푼 날짜: 2023-10-21
// https://www.acmicpc.net/problem/10800

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Ball {
public:
    int color;
    int size;
    int index;
    int value = 0;
    
    Ball() {}
    Ball(int c, int s, int i) {
        this->color = c;
        this->size = s;
        this->index = i;
    }
};

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<Ball> ball(n);
    
    for (int i = 0; i < n; i++) {
        int c, s;
        cin >> c >> s;
        
        ball[i] = Ball(c, s, i);
    }
    
    auto cmp_size = [](const Ball &b1, const Ball &b2) -> bool {return b1.size < b2.size; };
    auto cmp_index = [](const Ball &b1, const Ball &b2) -> bool {return b1.index < b2.index; };
    
    sort(ball.begin(), ball.end(), cmp_size);
    
    vector<int> color_sum(n);
    int total_sum = 0;
    int index = 0;
    
    while (index < n) {
        int size_now = ball[index].size;
        int temp_index = index;
        while (temp_index < n && ball[temp_index].size == size_now) {
            ball[temp_index].value = total_sum - color_sum[ball[temp_index].color];
            temp_index++;
        }
        
        while (index < temp_index) {
            total_sum += ball[index].size;
            color_sum[ball[index].color] += ball[index].size;
            index++;
        }
    }
    
    sort(ball.begin(), ball.end(), cmp_index);
    
    for (Ball b: ball) {
        cout << b.value << "\n";
    }
}
