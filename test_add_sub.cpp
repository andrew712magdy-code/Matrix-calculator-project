#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <sstream>
#include <iomanip>
using namespace std;

// Matrix is big (80 KB), so ask Visual Studio for a 16 MB stack instead of 1 MB.
#ifdef _MSC_VER
#pragma comment(linker, "/STACK:16777216")
#endif


// ========== class Matrix (Task 2) ==========
class Matrix {
public:
    int rows;
    int cols;
    float real[100][100];
    float imag[100][100];

    Matrix() {
        rows = 0;
        cols = 0;
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                real[i][j] = 0.0f;
                imag[i][j] = 0.0f;
            }
        }
    }
};

// ========== TASK 1: parseMatrix ==========
// checks if a string is a valid real number (handles +, -, and one '.')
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

// parses a single number token (real, imaginary, or a+bi) into re and im
bool parseComplex(string token, float& re, float& im) {
    re = 0;
    im = 0;
    if (token.length() == 0) return false;

    // pure real number
    if (token[token.length() - 1] != 'i') {
        if (!isValidReal(token)) return false;
        re = (float)atof(token.c_str());
        if (!isfinite(re)) return false;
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
        im = (float)atof(body.c_str());
        if (!isfinite(im)) return false;
        if (im == 0) im = 0;
        return true;
    }

    // real + imaginary (e.g. 3+2i, -3-2i)
    string realPart = body.substr(0, splitPos);
    string imagPart = body.substr(splitPos);

    if (!isValidReal(realPart)) return false;
    re = (float)atof(realPart.c_str());

    if (imagPart == "+") im = 1;
    else if (imagPart == "-") im = -1;
    else {
        if (!isValidReal(imagPart)) return false;
        im = (float)atof(imagPart.c_str());
    }

    if (!isfinite(re) || !isfinite(im)) return false;
    if (re == 0) re = 0;
    if (im == 0) im = 0;
    return true;
}

// validates the input string and fills Matrix m; returns false on ERROR
bool parseMatrix(string input, Matrix& m) {
    // must start with [ and end with ]
    if (input.length() < 3) return false;
    if (input[0] != '[' || input[input.length() - 1] != ']') return false;

    string inner = input.substr(1, input.length() - 2);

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

// ========== TASK 2: formatComplex, printMatrix ==========
string formatFloat(float val) {
    if (fabs(val) < 0.00005f) {
        val = 0.0f;
    }

    ostringstream out;
    out << fixed << setprecision(4) << val;
    string str = out.str();

    str.erase(str.find_last_not_of('0') + 1, string::npos);
    if (str.back() == '.') {
        str.pop_back();
    }
    if (str == "-0") {
        return "0";
    }
    return str;
}

string formatComplex(float r, float im) {
    if (fabs(r) < 1e11f) r = (float)(round((double)r * 10000.0) / 10000.0);
    if (fabs(im) < 1e11f) im = (float)(round((double)im * 10000.0) / 10000.0);

    if (fabs(r) < 0.00005f) r = 0.0f;
    if (fabs(im) < 0.00005f) im = 0.0f;

    if (r == 0.0f && im == 0.0f) {
        return "0";
    }
    else if (im == 0.0f) {
        return formatFloat(r);
    }
    else if (r == 0.0f) {
        if (im == 1.0f) return "i";
        if (im == -1.0f) return "-i";
        return formatFloat(im) + "i";
    }
    else {
        string res = formatFloat(r);
        if (im > 0.0f) {
            if (im == 1.0f) res += "+i";
            else res += "+" + formatFloat(im) + "i";
        }
        else {
            if (im == -1.0f) res += "-i";
            else res += formatFloat(im) + "i";
        }
        return res;
    }
}

void printMatrix(Matrix m) {
    cout << "[";
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            cout << formatComplex(m.real[i][j], m.imag[i][j]);

            if (j < m.cols - 1) {
                cout << " ";
            }
        }
        if (i < m.rows - 1) {
            cout << ";";
        }
    }
    cout << "]" << endl;
}

// ========== TASK 3: add, subtract ==========
// result = a + b. Returns false if the sizes are different.
bool add(Matrix a, Matrix b, Matrix& result) {
    if (a.rows != b.rows || a.cols != b.cols) return false;
    result.rows = a.rows;
    result.cols = a.cols;
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.real[i][j] = a.real[i][j] + b.real[i][j];
            result.imag[i][j] = a.imag[i][j] + b.imag[i][j];
            if (!isfinite(result.real[i][j]) || !isfinite(result.imag[i][j])) return false;
        }
    }
    return true;
}
// result = a - b. Returns false if the sizes are different.
bool subtract(Matrix a, Matrix b, Matrix& result) {
    if (a.rows != b.rows || a.cols != b.cols) return false;
    result.rows = a.rows;
    result.cols = a.cols;
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.real[i][j] = a.real[i][j] - b.real[i][j];
            result.imag[i][j] = a.imag[i][j] - b.imag[i][j];
            if (!isfinite(result.real[i][j]) || !isfinite(result.imag[i][j])) return false;
        }
    }
    return true;
}

// ========== Test main ==========
bool sameMatrix(Matrix a, Matrix b) {
    if (a.rows != b.rows || a.cols != b.cols) return false;
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            if (a.real[i][j] != b.real[i][j]) return false;
            if (a.imag[i][j] != b.imag[i][j]) return false;
        }
    }
    return true;
}

int main() {
    Matrix a, b, result, expected;
    bool ok = false;

    // 1. Test add.
    parseMatrix("[1 2;3 4]", a);
    parseMatrix("[5 6;7 8]", b);
    parseMatrix("[6 8;10 12]", expected);
    ok = add(a, b, result);
    printMatrix(result);
    if (ok && sameMatrix(result, expected)) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    // 2. Test subtract.
    parseMatrix("[-4 -4;-4 -4]", expected);
    ok = subtract(a, b, result);
    printMatrix(result);
    if (ok && sameMatrix(result, expected)) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    // 3. Test complex numbers: 1+2i plus 5+3i = 6+5i.
    parseMatrix("[1+2i 2;3 4]", a);
    parseMatrix("[5+3i 6;7 8]", b);
    parseMatrix("[6+5i 8;10 12]", expected);
    ok = add(a, b, result);
    printMatrix(result);
    if (ok && sameMatrix(result, expected)) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    // 4. Test different sizes. It must fail.
    parseMatrix("[1 2 3]", b);
    ok = add(a, b, result);
    if (!ok) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    // 5. Test subtract with different sizes. It must fail too.
    ok = subtract(a, b, result);
    if (!ok) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    // 6. Test subtract with complex numbers: 5+3i minus 1+2i = 4+i.
    parseMatrix("[5+3i 6;7 8]", a);
    parseMatrix("[1+2i 2;3 4]", b);
    parseMatrix("[4+i 4;4 4]", expected);
    ok = subtract(a, b, result);
    printMatrix(result);
    if (ok && sameMatrix(result, expected)) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    return 0;
}
