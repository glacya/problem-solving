// BOJ 2987 - 사과나무
// 난이도: Gold IV
// 푼 날짜: 2023-04-27
// https://www.acmicpc.net/problem/2987

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef pair<double, double> pd;

double area(pd p1, pd p2, pd p3) {
    double a1 = p1.first * (p2.second - p3.second);
    double a2 = p2.first * (p3.second - p1.second);
    double a3 = p3.first * (p1.second - p2.second);
    return std::abs(a1 + a2 + a3) / 2.0;
}

bool cramer(pd p1, pd p2, pd p3, pd point) {
    double x1 = p1.first;
    double x2 = p2.first;
    double x3 = p3.first;
    double y1 = p1.second;
    double y2 = p2.second;
    double y3 = p3.second;
    
    double p = point.first - x1;
    double q = point.second - y1;
    
    double d0 = (x2 - x1) * (y3 - y1) - (x3 - x1) * (y2 - y1);
    double d1 = p * (y3 - y1) - q * (x3 - x1);
    double d2 = q * (x2 - x1) - p * (y2 - y1);
    
    double c1 = d1 / d0;
    double c2 = d2 / d0;
    
    return c1 >= 0.0 && c2 >= 0.0 && (c1 + c2 <= 1.0);
}

int main()
{
    double x1, x2, x3, y1, y2, y3;
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
    
    pd p1 = make_pair(x1, y1);
    pd p2 = make_pair(x2, y2);
    pd p3 = make_pair(x3, y3);
    
    cout << fixed;
    cout.precision(1);
    cout << area(p1, p2, p3) << "\n";
    
    int N, trees = 0;
    cin >> N;
    
    for (int i = 0; i < N; i++) {
        double p, q;
        cin >> p >> q;
        
        if (cramer(p1, p2, p3, make_pair(p, q))) trees++;
    }
    
    cout << trees;

    return 0;
}
