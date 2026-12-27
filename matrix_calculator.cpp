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

string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

string readLine() {
    string line;
    if (!getline(cin, line)) fail();
    return trim(line);
}

bool isDigit(char c) { return isdigit(static_cast<unsigned char>(c)) != 0; }

// read an unsigned number at pos
bool readNumber(const string& s, size_t& pos, double& value) {
    size_t start = pos;
    bool digits = false;
    while (pos < s.size() && isDigit(s[pos])) { pos++; digits = true; }
    if (pos < s.size() && s[pos] == '.') {
        pos++;
        while (pos < s.size() && isDigit(s[pos])) { pos++; digits = true; }
    }
    if (!digits) { pos = start; return false; }
    if (pos < s.size() && (s[pos] == 'e' || s[pos] == 'E')) {
        pos++;
        if (pos < s.size() && (s[pos] == '+' || s[pos] == '-')) pos++;
        if (pos >= s.size() || !isDigit(s[pos])) fail();
        while (pos < s.size() && isDigit(s[pos])) pos++;
    }
    value = strtod(s.substr(start, pos - start).c_str(), NULL);
    if (value > FLT_MAX) fail();
    return true;
}

// 3, -2.5, 4i, -i, 3+4i, 1.5-2j
Cplx parseElement(const string& s) {
    size_t pos = 0;
    double re = 0, im = 0;
    bool hasRe = false, hasIm = false;

    while (pos < s.size()) {
        double sign = 1;
        if (s[pos] == '+' || s[pos] == '-') {
            if (s[pos] == '-') sign = -1;
            pos++;
        }
        else if (pos != 0) {
            fail();
        }
        double value = 1;
        bool hasNumber = readNumber(s, pos, value);
        if (pos < s.size() && (s[pos] == 'i' || s[pos] == 'j')) {
            if (hasIm) fail();
            pos++;
            im = sign * value;
            hasIm = true;
        }
        else {
            if (!hasNumber || hasRe || hasIm) fail();
            re = sign * value;
            hasRe = true;
        }
    }
    if (!hasRe && !hasIm) fail();
    return Cplx(re, im);
}

// Format: [a b c;d e f]
Matrix parseMatrix(const string& s) {
    if (s.size() < 2 || s[0] != '[' || s[s.size() - 1] != ']') fail();
    string body = s.substr(1, s.size() - 2) + ";";

    Matrix m;
    vector<Cplx> row;
    string token;
    for (size_t i = 0; i < body.size(); i++) {
        char c = body[i];
        if (c == ' ' || c == '\t' || c == ';') {
            if (!token.empty()) {
                row.push_back(parseElement(token));
                token.clear();
                if (row.size() > MAX_SIZE) fail();
            }
            if (c == ';') {
                if (row.empty()) fail();
                if (!m.empty() && row.size() != m[0].size()) fail();
                m.push_back(row);
                row.clear();
                if (m.size() > MAX_SIZE) fail();
            }
        }
        else {
            token += c;
        }
    }
    return m;
}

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

int main() {
    Matrix a = parseMatrix(readLine());
    string op = readLine();
    if (op.size() != 1 || string("+-*^TDI/").find(op) == string::npos) fail();
    char o = op[0];

    Matrix b;
    long long x = 0;
    if (o == '+' || o == '-' || o == '*' || o == '/') b = parseMatrix(readLine());
    if (o == '^') x = parsePower(readLine());

    // no extra input allowed
    string extra;
    while (getline(cin, extra))
        if (!trim(extra).empty()) fail();

    switch (o) {
    case '+': printMatrix(addSub(a, b, 1)); break;
    case '-': printMatrix(addSub(a, b, -1)); break;
    case '*': printMatrix(multiply(a, b)); break;
    case '/': printMatrix(multiply(a, inverse(b))); break;
    case '^': printMatrix(power(a, x)); break;
    case 'T': printMatrix(transpose(a)); break;
    case 'I': printMatrix(inverse(a)); break;
    case 'D': {
        Cplx d = determinant(a);
        checkRange(d);
        cout << formatValue(d, abs(d));
        break;
    }
    }
    return 0;
}
