#include <algorithm>
#include <cctype>
#include <cfloat>
#include <cmath>
#include <complex>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// math in double, output stays in float range
typedef complex<double> Cplx;
typedef vector<vector<Cplx> > Matrix;

const size_t MAX_SIZE = 100;

// any error: print ERROR and exit
void fail() {
    cout << "ERROR";
    exit(0);
}

Matrix transpose(const Matrix& a) {
    Matrix r(a[0].size(), vector<Cplx>(a.size()));
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < a[0].size(); j++)
            r[j][i] = a[i][j];
    return r;
}

double maxAbs(const Matrix& a) {
    double m = 0;
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < a[i].size(); j++)
            m = max(m, abs(a[i][j]));
    return m;
}

size_t pivotRow(const Matrix& a, size_t c) {
    size_t p = c;
    for (size_t r = c + 1; r < a.size(); r++)
        if (abs(a[r][c]) > abs(a[p][c])) p = r;
    return p;
}

Cplx determinant(Matrix a) {
    if (a.size() != a[0].size()) fail();
    size_t n = a.size();
    double tol = maxAbs(a) * n * 1e-13;
    Cplx det = 1;
    for (size_t c = 0; c < n; c++) {
        size_t p = pivotRow(a, c);
        if (abs(a[p][c]) <= tol) return 0;
        if (p != c) {
            swap(a[p], a[c]);
            det = -det;
        }
        det *= a[c][c];
        for (size_t r = c + 1; r < n; r++) {
            Cplx f = a[r][c] / a[c][c];
            for (size_t j = c; j < n; j++) a[r][j] -= f * a[c][j];
        }
    }
    return det;
}

// test main: transpose, maxAbs, pivotRow and determinant on small matrices
int main() {
    Matrix a(2, vector<Cplx>(3));
    a[0][0] = 1; a[0][1] = 2; a[0][2] = 3;
    a[1][0] = 4; a[1][1] = 5; a[1][2] = 6;
    Matrix t = transpose(a);
    cout << "transpose is " << t.size() << " x " << t[0].size() << ":";
    for (size_t i = 0; i < t.size(); i++) for (size_t j = 0; j < t[i].size(); j++) cout << " " << t[i][j];
    cout << "\n";

    Matrix b(2, vector<Cplx>(2));
    b[0][0] = 1; b[0][1] = -2.5; b[1][0] = 4; b[1][1] = 5.2;
    cout << "maxAbs = " << maxAbs(b) << "\n";
    cout << "pivotRow(col 0) = " << pivotRow(b, 0) << "\n";
    cout << "det = " << determinant(b) << "\n";

    Matrix c(3, vector<Cplx>(3));
    for (int i = 0; i < 3; i++) c[i][i] = i + 2;
    cout << "det of diag(2,3,4) = " << determinant(c) << "\n";
    return 0;
}
