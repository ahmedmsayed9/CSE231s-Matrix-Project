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

// test main: reads a line, trims it, then pulls the numbers out of it
int main() {
    string s = readLine();
    cout << "line: [" << s << "]\n";
    size_t pos = 0;
    double v;
    while (pos < s.size()) {
        if (readNumber(s, pos, v)) cout << "number: " << v << "\n";
        else pos++;
    }
    cout << "isDigit('7') = " << isDigit('7') << "\n";
    cout << "isDigit('x') = " << isDigit('x') << "\n";
    return 0;
}
