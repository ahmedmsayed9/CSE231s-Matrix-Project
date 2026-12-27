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

// test main: reads a matrix string and prints what came out of it
int main() {
    Matrix a = parseMatrix(readLine());
    cout << "rows = " << a.size() << ", cols = " << a[0].size() << "\n";
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < a[i].size(); j++) cout << a[i][j] << " ";
        cout << "\n";
    }
    cout << "parseElement(\"-2.5+4i\") = " << parseElement("-2.5+4i") << "\n";
    cout << "parseElement(\"3\") = " << parseElement("3") << "\n";
    return 0;
}
