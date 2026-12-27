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

bool isDigit(char c) { return isdigit(static_cast<unsigned char>(c)) != 0; }

long long parsePower(const string& s) {
    if (s.empty() || s.size() > 18) fail();
    for (size_t i = 0; i < s.size(); i++)
        if (!isDigit(s[i])) fail();
    long long x = atoll(s.c_str());
    if (x <= 0) fail();
    return x;
}

Matrix addSub(Matrix a, const Matrix& b, double sign) {
    if (a.size() != b.size() || a[0].size() != b[0].size()) fail();
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = 0; j < a[0].size(); j++)
            a[i][j] += sign * b[i][j];
    return a;
}

Matrix multiply(const Matrix& a, const Matrix& b) {
    if (a[0].size() != b.size()) fail();
    Matrix r(a.size(), vector<Cplx>(b[0].size()));
    for (size_t i = 0; i < a.size(); i++)
        for (size_t k = 0; k < b.size(); k++)
            for (size_t j = 0; j < b[0].size(); j++)
                r[i][j] += a[i][k] * b[k][j];
    return r;
}

Matrix identityMatrix(size_t n) {
    Matrix r(n, vector<Cplx>(n));
    for (size_t i = 0; i < n; i++) r[i][i] = 1;
    return r;
}

Matrix power(Matrix a, long long x) {
    if (a.size() != a[0].size()) fail();
    Matrix r = identityMatrix(a.size());
    while (x > 0) {
        if (x & 1) r = multiply(r, a);
        x >>= 1;
        if (x > 0) a = multiply(a, a);
    }
    return r;
}

// test main: builds matrices and tries the operations
int main() {
    Matrix a(2, vector<Cplx>(2)), b(2, vector<Cplx>(2));
    a[0][0] = 1; a[0][1] = 2; a[1][0] = 3; a[1][1] = 4;
    b[0][0] = 5; b[0][1] = 6; b[1][0] = 7; b[1][1] = 8;

    Matrix s = addSub(a, b, 1);
    cout << "a + b:"; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) cout << " " << s[i][j]; cout << "\n";

    Matrix d = addSub(a, b, -1);
    cout << "a - b:"; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) cout << " " << d[i][j]; cout << "\n";

    Matrix m = multiply(a, b);
    cout << "a * b:"; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) cout << " " << m[i][j]; cout << "\n";

    Matrix p = power(a, 2);
    cout << "a ^ 2:"; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) cout << " " << p[i][j]; cout << "\n";

    Matrix e = identityMatrix(3);
    cout << "identity 3:"; for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) cout << " " << e[i][j]; cout << "\n";

    cout << "parsePower(\"5\") = " << parsePower("5") << "\n";
    return 0;
}
