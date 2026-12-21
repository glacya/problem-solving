// BOJ 20149 - 선분 교차 3
// 난이도: Platinum IV
// 푼 날짜: 2023-06-17
// https://www.acmicpc.net/problem/20149

#include <iostream>
#include <algorithm>

using namespace std;
typedef long long ll;

ll gcd(ll a, ll b) {
    ll x = max(a, b);
    ll y = min(a, b);
    if (a == b) return a;
    if (y == 0) return a;
    if (y == 1) return 1;
    return gcd(y, x % y);
}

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
    
    if (answer) {
        cout << "1\n";
        // Calculate segment 1
        ll dy1 = y2 - y1;
        ll dx1 = x2 - x1;
        
        if (dx1 < 0) {
            dy1 *= -1;
            dx1 *= -1;
        }
        
        ll v1 = 0;
        if (dx1 == 0) {
            dy1 = 1;
            v1 = x1;
        }
        else if (dy1 == 0) {
            dx1 = 1;
            v1 = y1;
        }
        else {
            ll g1 = gcd(abs(dy1), dx1);
            dy1 = dy1 / g1;
            dx1 = dx1 / g1;
            v1 = y1 * dx1 - x1 * dy1;
        }
        
        
        // Calculate segment 2
        ll dy2 = y4 - y3;
        ll dx2 = x4 - x3;
        
        if (dx2 < 0) {
            dy2 *= -1;
            dx2 *= -1;
        }
        
        ll v2 = 0;
        
        if (dx2 == 0) {
            dy2 = 1;
            v2 = x3;
        }
        else if (dy2 == 0) {
            dx2 = 1;
            v2 = y3;
        }
        else {
            ll g2 = gcd(abs(dy2), dx2);
            dy2 = dy2 / g2;
            dx2 = dx2 / g2;
            v2 = y3 * dx2 - x3 * dy2;
        }
        
        // Filter out cases where two segments are colinear
        if (dy1 == dy2 && dx1 == dx2 && v1 == v2) {
            if (dx1 == 0) {
                if (max(y1, y2) == min(y3, y4)) {
                    cout << x1 << " " << max(y1, y2);
                }
                else if (max(y3, y4) == min(y1, y2)) {
                    cout << x1 << " " << max(y3, y4);
                }
            }
            else if (max(x1, x2) == min(x3, x4)) {
                if (x2 > x1) {
                    cout << x2 << " " << y2;
                }
                else {
                    cout << x1 << " " << y1;
                }
            }
            else if (max(x3, x4) == min(x1, x2)) {
               if (x4 > x3) {
                   cout << x4 << " " << y4;
               } 
               else {
                   cout << x3 << " " << y3;
               }
            }
            return 0;
        }
        
        double x = 0.0;
        double y = 0.0;
        if (dx1 == 0) {
            x = (double) x1;
            y = ((double) dy2 * x + (double) v2) / (double) dx2;
        }
        else if (dx2 == 0) {
            x = (double) x3;
            y = ((double) dy1 * x + (double) v1) / (double) dx1;
        }
        else {
            double m1 = (double) dy1 / (double) dx1;
            double m2 = (double) dy2 / (double) dx2;
            double n1 = (double) v1 / (double) dx1;
            double n2 = (double) v2 / (double) dx2;
            
            // cout << "Vs: " << v1 << " " << v2 << "\n";
            // cout << "Slope: " << m1 << " " << m2 << "\n";
            // cout << "Ns: " << n1 << " " << n2 << "\n";
            
            x = (n2 - n1) / (m1 - m2);
            y = (((double) dy1 * x + (double) v1) / (double) dx1);
        }
        
        cout << fixed;
        cout.precision(15);
        cout << x << " " << y;
    }
    else {
        cout << 0;
    }
    
    return 0;
}
