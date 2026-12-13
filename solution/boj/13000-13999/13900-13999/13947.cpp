// BOJ 13947 - Convex Contour
// 난이도: Platinum IV
// 푼 날짜: 2023-06-19
// https://www.acmicpc.net/problem/13947

#include <iostream>
#include <cmath>

using namespace std;

constexpr double PI = 3.1415926535;

double contour_end(char s) {
    switch (s) {
        case 'T': 
            return 1.5;
        case 'S':
            return 2.0;
        case 'C':
            return PI / 2.0;
    }
    return 0.0;
}

double sq(double x) {
    return x * x;
}

double TCcurve(int xd) {
    // Top of triangle: (x, y)
    double x = (double) xd;
    double y = sqrt(3.0) / 2.0;
    double a = 4.0 * sq(x) - 1.0;
    double b = -4.0 * x * (sqrt(3.0) - 1.0);
    double c = sq(sqrt(3.0) - 1.0) - 1.0;
    
    double m = (-b - sqrt(sq(b) - 4.0 * a * c)) / (2.0 * a);
    m = -1.0 / m;
    
    // cout << "m = " << m << "\n";
    double x_inter = 0.5 / sqrt(sq(m) + 1.0);
    double y_inter = 0.5 + 0.5 * m / sqrt(sq(m) + 1.0);
    
    double curve = (PI / 2.0 - atan(m)) * 0.5;
    double straight = sqrt(sq(x_inter - x) + sq(y_inter - y));
    // cout << "Result: " << curve << " " << straight << " " << (curve + straight) << "\n";
    return curve + straight;
}

int main()
{
    int N;
    cin >> N;
    
    char shapes[21];
    cin >> shapes;
    
    double ans = contour_end(shapes[0]) + contour_end(shapes[N - 1]);
    
    // cout << "Sum of ends: " << ans << "\n";
    
    int first_full = -1;
    if (shapes[0] == 'T') {
        for (int i = 0; i < N; i++) {
            if (shapes[i] != 'T') {
                first_full = i;
                break;
            }
        }
    }
    else {
        first_full = 0;
    }
    
    int last_full = -1;
    if (shapes[N - 1] == 'T') {
        for (int i = N - 1; i >= 0; i--) {
            if (shapes[i] != 'T') {
                last_full = i;
                break;
            }
        }
    }
    else {
        last_full = N - 1;
    }
    
    double upper = (double) (last_full - first_full);
    if (first_full < 0) {
        upper = (double) (N - 1);
    }
    else if (first_full > 0) {
        if (shapes[first_full] == 'S') {
            double x = 0.5 + (double) (first_full - 1);
            double y = (2.0 - sqrt(3.0)) / 2.0;
            upper += sqrt(sq(x) + sq(y)) + 0.5;
        }
        else {
            upper += TCcurve(first_full);
        }
    }
    
    if (last_full >= 0 && last_full < N - 1) {
        if (shapes[last_full] == 'S') {
            double x = 0.5 + (double) (N - 2 - last_full);
            double y = (2.0 - sqrt(3.0)) / 2.0;
            upper += sqrt(sq(x) + sq(y)) + 0.5;
        }
        else {
            upper += TCcurve(N - 1 - last_full);
        }
    }
    
    // cout << first_full << " " << last_full << "\n";
    
    double lower = (double) (N - 1);
    ans += lower;
    ans += upper;
    
    cout << fixed;
    cout.precision(10);
    cout << ans;

    return 0;
}
