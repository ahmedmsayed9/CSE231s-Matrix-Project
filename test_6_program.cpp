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

// ---- the functions tested here: printMatrix and the formatting it uses ----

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

void printMatrix(const Matrix& m) {
    // check all before printing
    for (size_t i = 0; i < m.size(); i++)
        for (size_t j = 0; j < m[i].size(); j++) checkRange(m[i][j]);
    double scale = maxAbs(m);

    cout << '[';
    for (size_t i = 0; i < m.size(); i++) {
        if (i) cout << ';';
        for (size_t j = 0; j < m[i].size(); j++) {
            if (j) cout << ' ';
            cout << formatValue(m[i][j], scale);
        }
    }
    cout << ']';
}

// ---------------------------------------------------------------------------
// Test main for printMatrix()
// Farida Mohamed Hafez - 2500376 - CSE231s Matrix Operations Project
//
// Build:  g++ test_6_program.cpp -o test_6_program
// Run:    ./test_6_program
// ---------------------------------------------------------------------------

static int passed = 0, failed = 0;

void checkOutput(const string& label, const string& got, const string& want) {
    if (got == want) {
        passed++;
        cout << "PASS  " << label << "   ->   " << got << "\n";
    } else {
        failed++;
        cout << "FAIL  " << label << "\n";
        cout << "      got  : " << got << "\n";
        cout << "      want : " << want << "\n";
    }
}

// printMatrix writes to cout, so we capture that text and compare it
string captureMatrix(const Matrix& m) {
    ostringstream out;
    streambuf* old = cout.rdbuf(out.rdbuf());
    printMatrix(m);
    cout.rdbuf(old);
    return out.str();
}

int main() {
    // 1) 2x2 with integer values
    Matrix a = { { Cplx(1, 0), Cplx(2, 0) }, { Cplx(3, 0), Cplx(4, 0) } };
    checkOutput("2x2 integers", captureMatrix(a), "[1 2;3 4]");

    // 2) complex values: 1+2i, a zero entry, and -i
    Matrix b = { { Cplx(1, 2), Cplx(0, 0) }, { Cplx(0, 0), Cplx(0, -1) } };
    checkOutput("complex values", captureMatrix(b), "[1+2i 0;0 -i]");

    // 3) 1/3 is printed with 4 decimals and no trailing zeros
    Matrix c = { { Cplx(1.0 / 3.0, 0) } };
    checkOutput("4-decimal rounding", captureMatrix(c), "[0.3333]");

    // 4) one row, negative and decimal values, single spaces only
    Matrix d = { { Cplx(-1, 0), Cplx(0.5, 0), Cplx(2.25, 0) } };
    checkOutput("row with negatives", captureMatrix(d), "[-1 0.5 2.25]");

    // 5) pure imaginary entries: never printed as 1i or -1i
    Matrix e = { { Cplx(0, 1), Cplx(0, -1) } };
    checkOutput("imaginary unit", captureMatrix(e), "[i -i]");

    cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed ? 1 : 0;
}
