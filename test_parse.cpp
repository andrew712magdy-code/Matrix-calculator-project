#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;


class Matrix {
public:
    int rows;
    int cols;
    float real[100][100];
    float imag[100][100];
};

bool isValidReal(string s) {
    if (s.length() == 0) return false;

    int start = 0;
    if (s[0] == '+' || s[0] == '-') start = 1;
    if (start == (int)s.length()) return false;

    bool hasDigit = false;
    bool hasDot = false;

    for (int k = start; k < (int)s.length(); k++) {
        char c = s[k];
        if (c >= '0' && c <= '9') {
            hasDigit = true;
        }
        else if (c == '.') {
            if (hasDot) return false;
            hasDot = true;
        }
        else {
            return false;
        }
    }
    return hasDigit;
}

bool parseComplex(string token, float& re, float& im) {
    re = 0;
    im = 0;
    if (token.length() == 0) return false;

    // pure real number
    if (token[token.length() - 1] != 'i') {
        if (!isValidReal(token)) return false;
        re = atof(token.c_str());
        if (re == 0) re = 0;
        return true;
    }

    string body = token.substr(0, token.length() - 1);

    if (body == "" || body == "+") { im = 1; return true; }
    if (body == "-") { im = -1; return true; }

    // find + or - between real and imaginary parts
    int splitPos = -1;
    for (int k = 1; k < (int)body.length(); k++) {
        if (body[k] == '+' || body[k] == '-') {
            splitPos = k;
            break;
        }
    }

    // pure imaginary (e.g. 4i, -2.5i)
    if (splitPos == -1) {
        if (!isValidReal(body)) return false;
        im = atof(body.c_str());
        if (im == 0) im = 0;
        return true;
    }

    // real + imaginary (e.g. 3+2i, -3-2i)
    string realPart = body.substr(0, splitPos);
    string imagPart = body.substr(splitPos);

    if (!isValidReal(realPart)) return false;
    re = atof(realPart.c_str());

    if (imagPart == "+") im = 1;
    else if (imagPart == "-") im = -1;
    else {
        if (!isValidReal(imagPart)) return false;
        im = atof(imagPart.c_str());
    }

    if (re == 0) re = 0;
    if (im == 0) im = 0;
    return true;
}

bool parseMatrix(string s, Matrix& m) {
    // must start with [ and end with ]
    if (s.length() < 3) return false;
    if (s[0] != '[' || s[s.length() - 1] != ']') return false;

    string inner = s.substr(1, s.length() - 2);

    // allow only digits, '.', '+', '-', 'i', ';', and space
    for (int k = 0; k < (int)inner.length(); k++) {
        char c = inner[k];
        bool ok = (c >= '0' && c <= '9') || c == '.' ||
            c == '+' || c == '-' || c == 'i' ||
            c == ';' || c == ' ';
        if (!ok) return false;
    }

    inner += ';';
    int r = 0;
    int expectedCols = -1;
    string rowStr = "";

    for (int k = 0; k < (int)inner.length(); k++) {
        if (inner[k] != ';') {
            rowStr += inner[k];
        }
        else {
            if (r >= 100) return false;

            rowStr += ' ';
            int c = 0;
            string token = "";

            for (int j = 0; j < (int)rowStr.length(); j++) {
                if (rowStr[j] != ' ') {
                    token += rowStr[j];
                }
                else if (token.length() > 0) {
                    if (c >= 100) return false;

                    float re, im;
                    if (!parseComplex(token, re, im)) return false;

                    m.real[r][c] = re;
                    m.imag[r][c] = im;
                    c++;
                    token = "";
                }
            }

            if (c == 0) return false;
            if (expectedCols == -1) expectedCols = c;
            else if (c != expectedCols) return false;

            r++;
            rowStr = "";
        }
    }

    if (r == 0 || expectedCols <= 0) return false;
    m.rows = r;
    m.cols = expectedCols;
    return true;
}
int main() {
    static Matrix m;

    // valid input with complex numbers
    if (parseMatrix("[3+2i -i;5 0]", m) &&
        m.rows == 2 && m.cols == 2 &&
        m.real[0][0] == 3 && m.imag[0][0] == 2 &&
        m.real[0][1] == 0 && m.imag[0][1] == -1 &&
        m.real[1][0] == 5 && m.imag[1][0] == 0)
        cout << "Test 1 ([3+2i -i;5 0]): PASS" << endl;
    else
        cout << "Test 1 ([3+2i -i;5 0]): ERROR" << endl;

    // valid real matrix
    if (parseMatrix("[1 -2.5;4 5.2]", m) &&
        m.rows == 2 && m.cols == 2 &&
        m.real[0][0] == 1 && m.real[0][1] == -2.5f &&
        m.real[1][0] == 4 && m.real[1][1] == 5.2f)
        cout << "Test 2 ([1 -2.5;4 5.2]): PASS" << endl;
    else
        cout << "Test 2 ([1 -2.5;4 5.2]): ERROR" << endl;

    // wrong brackets
    if (parseMatrix("{1 2;3 4}", m))
        cout << "Test 3 ({1 2;3 4}): PASS" << endl;
    else
        cout << "Test 3 ({1 2;3 4}): ERROR" << endl;

    // bad character
    if (parseMatrix("[1 # 2;3 4]", m))
        cout << "Test 4 ([1 # 2;3 4]): PASS" << endl;
    else
        cout << "Test 4 ([1 # 2;3 4]): ERROR" << endl;

    return 0;
}