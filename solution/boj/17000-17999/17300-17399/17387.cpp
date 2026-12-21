// BOJ 17387 - 선분 교차 2
// 난이도: Gold II
// 푼 날짜: 2023-03-23
// https://www.acmicpc.net/problem/17387

#include <iostream>
#include <algorithm>

using namespace std;
typedef long long ll;

int main() {
    ll x1, y1, x2, y2, x3, y3, x4, y4;
    cin >> x1 >> y1 >> x2 >> y2;
    cin >> x3 >> y3 >> x4 >> y4;
    
    bool answer = false;
    
    // Pass 1: Think about the rectangles, where their diagonal lines are given line segments, respectively.
    // Then, check if the rectangles have intersection. If they have no intersection, the line segments cannot cross.
    auto l1xp = minmax(x1, x2);
    auto l1yp = minmax(y1, y2);
    auto l2xp = minmax(x3, x4);
    auto l2yp = minmax(y3, y4);
    
    bool x_cross = (l2xp.second >= l1xp.first && l1xp.second >= l2xp.first);
    bool y_cross = (l2yp.second >= l1yp.first && l1yp.second >= l2yp.first);
    
    // Pass 2: Now, for each line segment, check if the endpoints of another line segment lie on the different side of the initial segment.
    // This is done by translating the endpoints by the direction parallel to the initial segment, and compare the y-coordinate of them.
    if (x_cross && y_cross) {
        ll dx1 = x2 - x1;
        ll comp1 = y1 * dx1;
        ll trans_y3 = (x1 - x3) * (y2 - y1) + y3 * dx1;
        ll trans_y4 = (x1 - x4) * (y2 - y1) + y4 * dx1;
        bool l2_phase_cross = !((trans_y3 > comp1 && trans_y4 > comp1) || 
                                (trans_y3 < comp1 && trans_y4 < comp1));
        
        ll dx2 = x4 - x3;
        ll comp2 = y3 * dx2;
        ll trans_y1 = (x3 - x1) * (y4 - y3) + y1 * dx2;
        ll trans_y2 = (x3 - x2) * (y4 - y3) + y2 * dx2;
        bool l1_phase_cross = !((trans_y1 > comp2 && trans_y2 > comp2) || 
                                (trans_y1 < comp2 && trans_y2 < comp2));
        
        answer = l2_phase_cross && l1_phase_cross;
    }
    
    cout << answer ? 1 : 0;
    return 0;
}
