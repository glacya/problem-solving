// BOJ 3878 - 점 분리
// 난이도: Platinum II
// 푼 날짜: 2026-12-19
// https://www.acmicpc.net/problem/3878

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int cross(int x1, int y1, int x2, int y2) {
    // cerr << format("cross({}, {}, {}, {})\n", x1, y1, x2, y2);
    return x1 * y2 - x2 * y1;
}

int inner(int x1, int y1, int x2, int y2) {
    return x1 * x2 + y1 * y2;
}

int sign(int x) {
    if (x == 0) return x;
    return x > 0 ? 1 : -1;
}

struct Point {
    int x;
    int y;
    int rx = 0;
    int ry = 0;

    Point() {}
    Point(int x, int y) : x(x), y(y) {}
    Point(int x, int y, int rx, int ry) : x(x), y(y), rx(rx), ry(ry) {}

    bool operator<(const Point &other) const {
        int cv = cross(this->rx, this->ry, other.rx, other.ry);

        if (cv != 0) {
            return cv > 0;
        }

        if (this->y != other.y) {
            return this->y < other.y;
        }

        return this->x < other.x;
    }
};

// Find whether AB and CD interleaves
bool interleave(Point &a, Point &b, Point &c, Point &d) {
    int acd_ccw = cross(a.x - c.x, a.y - c.y, d.x - c.x, d.y - c.y);
    int bcd_ccw = cross(b.x - c.x, b.y - c.y, d.x - c.x, d.y - c.y);
    int cab_ccw = cross(c.x - a.x, c.y - a.y, b.x - a.x, b.y - a.y);
    int dab_ccw = cross(d.x - a.x, d.y - a.y, b.x - a.x, b.y - a.y);

    if (acd_ccw == 0) {
        int da_dc = sign(inner(d.x - a.x, d.y - a.y, d.x - c.x, d.y - c.y));
        int ca_cd = sign(inner(c.x - a.x, c.y - a.y, c.x - d.x, c.y - d.y));

        if (da_dc == ca_cd) return true;
    }
    
    if (bcd_ccw == 0) {
        int db_dc = sign(inner(d.x - b.x, d.y - b.y, d.x - c.x, d.y - c.y));
        int cb_cd = sign(inner(c.x - b.x, c.y - b.y, c.x - d.x, c.y - d.y));

        if (db_dc == cb_cd) return true;
    }
    
    if (cab_ccw == 0) {
        int bc_ba = sign(inner(b.x - c.x, b.y - c.y, b.x - a.x, b.y - a.y));
        int ac_ab = sign(inner(a.x - c.x, a.y - c.y, a.x - b.x, a.y - b.y));

        if (bc_ba == ac_ab) return true;
    }
    
    if (dab_ccw == 0) {
        int bd_ba = sign(inner(b.x - d.x, b.y - d.y, b.x - a.x, b.y - a.y));
        int ad_ab = sign(inner(a.x - d.x, a.y - d.y, a.x - b.x, a.y - b.y));

        if (bd_ba == ad_ab) return true;
    }

    if (acd_ccw == 0 || bcd_ccw == 0 || cab_ccw == 0 || dab_ccw == 0) return false;

    bool cd_at_same_side_wrt_ab = (cab_ccw > 0 && dab_ccw > 0) || (cab_ccw < 0 && dab_ccw < 0);
    bool ab_at_same_side_wrt_cd = (acd_ccw > 0 && bcd_ccw > 0) || (acd_ccw < 0 && bcd_ccw < 0);

    return !(cd_at_same_side_wrt_ab || ab_at_same_side_wrt_cd);
}

vector<Point> convex_hull(vector<Point> &points) {
    int n = (int) points.size();

    if (n <= 1) {
        return points;
    }

    sort(points.begin(), points.end());

    for (int i = 1; i < n; i++) {
        points[i].rx = points[i].x - points[0].x;
        points[i].ry = points[i].y - points[0].y;
    }

    sort(points.begin() + 1, points.end());
    // points.push_back(points[0]);

    stack<Point> collected;
    collected.push(points[0]);
    collected.push(points[1]);

    // Graham scan.
    int index = 2;

    while (index < n) {
        Point p3 = points[index];

        while (collected.size() >= 2) {
            Point p1, p2;
            p2 = collected.top();
            collected.pop();
            p1 = collected.top();

            int ccw = cross(p2.rx - p1.rx, p2.ry - p1.ry, p3.rx - p2.rx, p3.ry - p2.ry);

            if (ccw > 0) {
                collected.push(p2);
                break;
            }
        }
        
        collected.push(p3);
        index++;
    }

    // collected.pop();

    int chn = collected.size();
    vector<Point> result(chn);
    
    while (!collected.empty()) {
        result[--chn] = collected.top();
        collected.pop();
    }

    return result;
}

bool determine(vector<Point> &black_convex_hull, vector<Point> &white_convex_hull) {
    int b = black_convex_hull.size();
    int w = white_convex_hull.size();
    
    if (w == 1) {
        return true;
    }
    
    bool failed = false;
    for (int i = 0; i < b; i++) {
        bool consistency = false;
        bool computed = false;
        failed = true;

        Point p = black_convex_hull[i];
        Point np = black_convex_hull[(i + 1) % b];

        cerr << format("Pivot point {}, {}\n", p.x, p.y);

        for (int j = 0; j < w; j++) {
            int j2 = (j + 1) % w;

            Point p1 = white_convex_hull[j];
            Point p2 = white_convex_hull[j2];

            cerr << format("Calculate CCW of ({}, {}) and ({}, {})\n", p1.x - p.x, p1.y - p.y, p2.x - p.x, p2.y - p.y);

            int ccw = cross(p1.x - p.x, p1.y - p.y, p2.x - p.x, p2.y - p.y);
            int inp = inner(p1.x - p.x, p1.y - p.y, p2.x - p.x, p2.y - p.y);

            cerr << format("ccw = {}, inp = {}\n", ccw, inp);

            if (ccw == 0) {
                if (inp < 0) {
                    failed = true;
                    computed = true;
                    break;
                }
            }
            else {
                if (!computed) {
                    consistency = ccw > 0;
                    computed = true;
                }
                else {
                    if (consistency != (ccw > 0)) {
                        cerr << "\tFound inconsistency, survived.\n";
                        failed = false;
                        break;
                    }
                }
            }

            if (b > 1 && interleave(p, np, p1, p2)) {
                cerr << "\tWith extra point " << np.x << ", " << np.y;
                cerr << ", it is found to be interleaving.. failed.\n";

                failed = true;
                computed = true;
                break;
            }
        }

        if (!computed) {
            failed = false;
        }

        if (computed && failed) {
            break;
        }
    }

    return !failed;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    
    for (int k = 1; k <= t; k++) {
        cerr << format("\n\n\n\nTC {}\n\n\n\n", k);
        int n, m;
        cin >> n >> m;
        
        vector<Point> blacks(n);
        vector<Point> whites(m);
        
        for (int i = 0; i < n; i++) {
            cin >> blacks[i].x >> blacks[i].y;
        }

        for (int i = 0; i < m; i++) {
            cin >> whites[i].x >> whites[i].y;
        }

        if (n == 0 || m == 0) {
            cout << "YES\n";
            continue;
        }

        vector<Point> black_convex_hull = convex_hull(blacks);
        vector<Point> white_convex_hull = convex_hull(whites);

        cerr << "Black convex hull\n";
        for (Point &p: black_convex_hull) {
            cerr << format("({}, {})\n", p.x, p.y);
        }

        cerr << "White convex hull\n";
        for (Point &p: white_convex_hull) {
            cerr << format("({}, {})\n", p.x, p.y);
        }

        if (determine(black_convex_hull, white_convex_hull) && determine(white_convex_hull, black_convex_hull)) {
            cout << "YES\n";
        }
        else {
            cout << "NO\n";
        }
    }

    return 0;
}
