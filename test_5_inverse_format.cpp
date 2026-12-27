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

double maxAbs(const Matrix& a) {
    double m = 0;
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < a[i].size(); j++)
            m = max(m, abs(a[i][j]));
    return m;
}

Matrix identityMatrix(size_t n) {
    Matrix r(n, vector<Cplx>(n));
    for (size_t i = 0; i < n; i++) r[i][i] = 1;
    return r;
}

size_t pivotRow(const Matrix& a, size_t c) {
    size_t p = c;
    for (size_t r = c + 1; r < a.size(); r++)
        if (abs(a[r][c]) > abs(a[p][c])) p = r;
    return p;
}

// result must fit in a float
void checkRange(Cplx v) {
    if (!(abs(v) <= FLT_MAX)) fail();
}

// up to 4 decimals, no trailing zeros
string formatReal(double x, double scale) {
    if (fabs(x) >= 1e7) { ostringstream big; big << x; return big.str(); }
    char buf[64];
    snprintf(buf, sizeof(buf), "%.4f", x);
    string s = buf;
    s.erase(s.find_last_not_of('0') + 1);
    if (s.back() == '.') s.pop_back();
    if (s == "0" || s == "-0") {
        if (x != 0 && fabs(x) >= scale * 1e-2) { ostringstream c; c << x; return c.str(); }
        return "0";
    }
    return s;
}

string formatValue(Cplx v, double scale) {
    string re = formatReal(v.real(), scale);
    string im = formatReal(v.imag(), scale);
    if (im == "0") return re;

    string imag = im + "i";
    if (imag == "1i") imag = "i";
    if (imag == "-1i") imag = "-i";
    if (re == "0") return imag;
    if (imag[0] != '-') imag = "+" + imag;
    return re + imag;
}

Matrix inverse(Matrix a) {
    if (a.size() != a[0].size()) fail();
    size_t n = a.size();
    double tol = maxAbs(a) * n * 1e-13;
    Matrix inv = identityMatrix(n);
    for (size_t c = 0; c < n; c++) {
        size_t p = pivotRow(a, c);
        if (abs(a[p][c]) <= tol) fail();  // singular
        swap(a[p], a[c]);
        swap(inv[p], inv[c]);
        Cplx pivot = a[c][c];
        for (size_t j = 0; j < n; j++) {
            a[c][j] /= pivot;
            inv[c][j] /= pivot;
        }
        for (size_t r = 0; r < n; r++) {
            if (r == c) continue;
            Cplx f = a[r][c];
            for (size_t j = 0; j < n; j++) {
                a[r][j] -= f * a[c][j];
                inv[r][j] -= f * inv[c][j];
            }
        }
    }
    return inv;
}

// test main: inverse and the number formatting
int main() {
    Matrix a(2, vector<Cplx>(2));
    a[0][0] = 1; a[0][1] = 2; a[1][0] = 3; a[1][1] = 4;
    Matrix inv = inverse(a);
    cout << "inverse of [1 2;3 4]:";
    for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) cout << " " << formatValue(inv[i][j], maxAbs(inv));
    cout << "\n";

    Matrix i3 = identityMatrix(3);
    Matrix inv3 = inverse(i3);
    cout << "inverse of identity 3:";
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) cout << " " << formatValue(inv3[i][j], 1);
    cout << "\n";

    cout << "format 0.5 = " << formatValue(0.5, 1) << "\n";
    cout << "format -2 = " << formatValue(-2, 1) << "\n";
    cout << "format 0.00001 = " << formatValue(0.00001, 0.00001) << "\n";
    cout << "format 3+4i = " << formatValue(Cplx(3, 4), 5) << "\n";
    return 0;
}
