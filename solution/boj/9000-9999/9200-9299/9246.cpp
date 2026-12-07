// BOJ 9246 - 다트판
// 난이도: Gold II
// 푼 날짜: 2023-04-11
// https://www.acmicpc.net/problem/9246

#include <iostream>
#include <cmath>

using namespace std;

double integrate(double constant, double r1, double r2, double sigma) {
    return constant * (exp(-(r1 * r1 / 2.0 / sigma / sigma)) - exp(-(r2 * r2 / 2.0 / sigma / sigma)));
}

double expectation(double b1, double b2, double t1, double t2, double d1, double d2, double sigma) {
    return integrate(50.0, 0.0, b1, sigma) + integrate(25.0, b1, b2, sigma) + integrate(10.5, b2, t1, sigma) +
        integrate(31.5, t1, t2, sigma) + integrate(10.5, t2, d1, sigma) + integrate(21.0, d1, d2, sigma);
}

int main()
{
    double b1, b2, t1, t2, d1, d2, sigma;
    cin >> b1 >> b2 >> t1 >> t2 >> d1 >> d2 >> sigma;
    cout << fixed;
    cout.precision(8);
    cout << expectation(b1, b2, t1, t2, d1, d2, sigma);
    return 0;
}
