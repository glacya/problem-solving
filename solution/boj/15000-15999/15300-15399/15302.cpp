// BOJ 15302 - Triangle to Hexagon
// 난이도: Platinum IV
// 푼 날짜: 2026-12-25
// https://www.acmicpc.net/problem/15302

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

class Point {
public:
    ld x;
    ld y;

    Point() {}
    Point(ld x, ld y): x(x), y(y) {}
};

class Line {
public:
    ld m;
    ld n;
    bool inf = false;

    Line(){}
    Line(Point &p): n(p.x), inf(true) {}
    Line(Point &p, ld m): m(m), n(p.y - m * p.x) {}
    Line(Point &p1, Point &p2) {
        if (p1.x == p2.x) {
            this->inf = true;
            this->n = p1.x;
        }
        else {
            ld s = (p2.y - p1.y) / (p2.x - p1.x);
            this->m = s;
            this->n = p1.y - s * p1.x;
            this->inf = false;
        }
    }
};

Point intersection(Line &l1, Line &l2) {
    if (l1.inf) {
        ld x = l1.n;
        ld y = l2.m * x + l2.n;
        return Point(x, y);
    }

    if (l2.inf) {
        ld x = l2.n;
        ld y = l1.m * x + l1.n;

        return Point(x, y);
    }

    ld x = (l2.n - l1.n) / (l1.m - l2.m);
    ld y = l1.m * x + l1.n;

    return Point(x, y);

}

ld sq(ld x) {
    return x * x;
}

ld distance(Point &p1, Point &p2) {
    ld dx = p1.x - p2.x;
    ld dy = p1.y - p2.y;

    return sqrt(sq(dx) + sq(dy));
}

int main()
{
    int t;
    cin >> t;

    cout << fixed << setprecision(4);

    for (int i = 0; i < t; i++) {
        int k;
        ld ax, ay, bx, by, cx, cy;

        ax = 0.0;
        ay = 0.0;
        by = 0.0;

        cin >> k >> bx >> cx >> cy;

        Point A(ax, ay);
        Point B(bx, by);
        Point C(cx, cy);

        Line AB = Line(A, B);
        Line AC = Line(A, C);
        Line BC = Line(B, C);

        ld triangle_perimeter = distance(A, B) + distance(B, C) + distance(C, A);
        ld incircle_radius = abs(bx) * abs(cy) / triangle_perimeter;

        ld ivx = (cx / sqrt(sq(cx) + sq(cy))) + bx / abs(bx);
        ld ivy = cy / sqrt(sq(cx) + sq(cy));
        ld ix = ivx / abs(ivy) * incircle_radius;
        ld iy = ivy / abs(ivy) * incircle_radius;

        Point I(ix, iy);
        Point O(bx / 2.0, (sq(cx) + sq(cy) - bx * cx) / (2.0 * cy));

        Line AI(A, I);      // M
        Line BI(B, I);      // N
        Line CI(C, I);      // P

        Line AIorth = AI.inf ? Line(O, 0.0) : (AI.m == 0.0 ? Line(O) : Line(O, -1.0 / AI.m));
        Line BIorth = BI.inf ? Line(O, 0.0) : (BI.m == 0.0 ? Line(O) : Line(O, -1.0 / BI.m));
        Line CIorth = CI.inf ? Line(O, 0.0) : (CI.m == 0.0 ? Line(O) : Line(O, -1.0 / CI.m));

        Point AIM = intersection(AI, AIorth);
        Point BIM = intersection(BI, BIorth);
        Point CIM = intersection(CI, CIorth);

        Point M(AIM.x + AIM.x - A.x, AIM.y + AIM.y - A.y);
        Point N(BIM.x + BIM.x - B.x, BIM.y + BIM.y - B.y);
        Point P(CIM.x + CIM.x - C.x, CIM.y + CIM.y - C.y);

        Line MN(M, N);
        Line NP(N, P);
        Line MP(M, P);

        // cerr << "IV vector: " << ivx << " " << ivy << "\n";
        // cerr << "Incircle at: " << I.x << " " << I.y << " " << incircle_radius << "\n";
        // cerr << "Outcircle at: " << O.x << " " << O.y << "\n";
        // cerr << "Point A: " << A.x << " " << A.y << "\n";
        // cerr << "Point B: " << B.x << " " << B.y << "\n";
        // cerr << "Point C: " << C.x << " " << C.y << "\n";
        // cerr << "Line AI: " << AI.m << " " << AI.n << " " << AI.inf << "\n";
        // cerr << "Line BI: " << BI.m << " " << BI.n << " " << BI.inf << "\n";
        // cerr << "Line CI: " << CI.m << " " << CI.n << " " << CI.inf << "\n";
        // cerr << "Line AIo: " << AIorth.m << " " << AIorth.n << " " << AIorth.inf << "\n";
        // cerr << "Line BIo: " << BIorth.m << " " << BIorth.n << " " << BIorth.inf <<"\n";
        // cerr << "Line CIo: " << CIorth.m << " " << CIorth.n << " " << CIorth.inf <<"\n";
        // cerr << format("Point AIM: {}, {}\n", AIM.x, AIM.y);
        // cerr << format("Point BIM: {}, {}\n", BIM.x, BIM.y);
        // cerr << format("Point CIM: {}, {}\n", CIM.x, CIM.y);
        // cerr << "Point M: " << M.x << " " << M.y << "\n";
        // cerr << "Point N: " << N.x << " " << N.y << "\n";
        // cerr << "Point P: " << P.x << " " << P.y << "\n";
        // cerr << "Line MN: " << MN.m << " " << MN.n << " " << MN.inf <<"\n";
        // cerr << "Line NP: " << NP.m << " " << NP.n << " " << NP.inf <<"\n";
        // cerr << "Line MP: " << MP.m << " " << MP.n << " " << MP.inf <<"\n";

        Point E = intersection(NP, AB);
        Point F = intersection(NP, AC);
        Point G = intersection(MN, AC);
        Point H = intersection(MN, BC);
        Point J = intersection(MP, BC);
        Point K = intersection(MP, AB);

        // cerr << format("Point E: {} {}\n", E.x, E.y);
        // cerr << format("Point F: {} {}\n", F.x, F.y);
        // cerr << format("Point G: {} {}\n", G.x, G.y);
        // cerr << format("Point H: {} {}\n", H.x, H.y);
        // cerr << format("Point J: {} {}\n", J.x, J.y);
        // cerr << format("Point K: {} {}\n", K.x, K.y);

        cout << k << " ";
        cout << distance(E, F) << " ";
        cout << distance(F, G) << " ";
        cout << distance(G, H) << " ";
        cout << distance(H, J) << " ";
        cout << distance(J, K) << " ";
        cout << distance(K, E);

        if (i < t - 1) cout << "\n";
    }

    return 0;

}
