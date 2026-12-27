#include <iostream>
#include <iomanip>
#include <cmath>
#include <sstream>
#include <string>
#include <cstdlib>
using namespace std;

// Matrix is big (80 KB), so ask Visual Studio for a 16 MB stack instead of 1 MB.
#ifdef _MSC_VER
#pragma comment(linker, "/STACK:16777216")
#endif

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

Matrix transpose(Matrix a) {
    Matrix result;
    result.rows = a.cols;
    result.cols = a.rows;

    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.real[j][i] = a.real[i][j];
            result.imag[j][i] = a.imag[i][j];
        }
    }
    return result;
}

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

bool multiply(Matrix a, Matrix b, Matrix& result) {

    // this is for negative and zero rows and columns
    if (a.rows <= 0 || a.cols <= 0 || b.rows <= 0 || b.cols <= 0)
    {
        return false;
    }

    // this is for rows and columns more than hundred
    if (a.rows > 100 || a.cols > 100 || b.rows > 100 || b.cols > 100)
    {
        return false;
    }

    // this is for multiplying matrices of different sizes since nxm * mxp = nxp
    if (a.cols != b.rows)
    {
        return false;
    }


    Matrix temp = {};
    temp.rows = a.rows;
    temp.cols = b.cols;

    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            float sumReal = 0.0f;
            float sumImag = 0.0f;

            for (int k = 0; k < a.cols; k++) {
                float ar = a.real[i][k];
                float ai = a.imag[i][k];
                float br = b.real[k][j];
                float bi = b.imag[k][j];

                sumReal += (ar * br) - (ai * bi);
                sumImag += (ar * bi) + (ai * br);
            }

            if (!isfinite(sumReal) || !isfinite(sumImag)) {
                return false;
            }
            temp.real[i][j] = sumReal;
            temp.imag[i][j] = sumImag;
        }
    }

    result = temp;
    return true;
}

bool power(Matrix a, int exp, Matrix& result) {

    //rejects zero or negative or more than hundred rows and columns
    if (a.rows <= 0 || a.cols <= 0 || a.rows > 100 || a.cols > 100) {
        return false;
    }

    //compatible size check
    if (a.rows != a.cols || exp <= 0) {
        return false;
    }

    Matrix base = a;
    Matrix current;
    current.rows = a.rows;
    current.cols = a.cols;
    for (int i = 0; i < a.rows; i++) {
        current.real[i][i] = 1.0f;
    }

    int e = exp;
    while (e > 0) {
        if (e % 2 == 1) {
            Matrix next;
            if (!multiply(current, base, next)) {
                return false;
            }
            current = next;
        }
        e /= 2;
        if (e > 0) {
            Matrix next;
            if (!multiply(base, base, next)) {
                return false;
            }
            base = next;
        }
    }

    result = current;
    return true;
}

bool determinant(Matrix a, float& resReal, float& resImag) {
    resReal = 0;
    resImag = 0;

    if (a.rows != a.cols || a.rows <= 0 || a.rows > 100) {
        return false;
    }

    int n = a.rows;
    double re[100][100];
    double im[100][100];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            re[i][j] = a.real[i][j];
            im[i][j] = a.imag[i][j];
            if (!isfinite(re[i][j]) || !isfinite(im[i][j])) {
                return false;
            }
        }
    }

    int sign = 1;
    for (int col = 0; col < n; col++) {
        int pivotRow = -1;
        double bestMag = 0;
        for (int r = col; r < n; r++) {
            double mag = re[r][col] * re[r][col] + im[r][col] * im[r][col];
            if (mag > bestMag) {
                bestMag = mag;
                pivotRow = r;
            }
        }

        if (pivotRow == -1) {
            return true;
        }

        if (pivotRow != col) {
            for (int j = 0; j < n; j++) {
                double tempRe = re[col][j];
                double tempIm = im[col][j];
                re[col][j] = re[pivotRow][j];
                im[col][j] = im[pivotRow][j];
                re[pivotRow][j] = tempRe;
                im[pivotRow][j] = tempIm;
            }
            sign = -sign;
        }

        double pivRe = re[col][col];
        double pivIm = im[col][col];
        double denom = bestMag;

        for (int r = col + 1; r < n; r++) {
            double belowRe = re[r][col];
            double belowIm = im[r][col];
            if (belowRe == 0 && belowIm == 0) continue;
            re[r][col] = 0;
            im[r][col] = 0;

            for (int j = col + 1; j < n; j++) {
                double leftRe = pivRe * re[r][j] - pivIm * im[r][j];
                double leftIm = pivRe * im[r][j] + pivIm * re[r][j];
                double rightRe = belowRe * re[col][j] - belowIm * im[col][j];
                double rightIm = belowRe * im[col][j] + belowIm * re[col][j];
                double diffRe = leftRe - rightRe;
                double diffIm = leftIm - rightIm;

                double tolerance = col * 1e-13;
                double sizeRe = fabs(belowRe * re[col][j]) + fabs(belowIm * im[col][j]);
                double sizeIm = fabs(belowRe * im[col][j]) + fabs(belowIm * re[col][j]);
                if (fabs(diffRe) < tolerance * sizeRe) diffRe = 0;
                if (fabs(diffIm) < tolerance * sizeIm) diffIm = 0;

                // Divide by the pivot using its complex conjugate.
                re[r][j] = (diffRe * pivRe + diffIm * pivIm) / denom;
                im[r][j] = (diffIm * pivRe - diffRe * pivIm) / denom;
            }
        }
    }

    long double detRe = sign;
    long double detIm = 0;
    for (int i = 0; i < n; i++) {
        long double newRe = detRe * re[i][i] - detIm * im[i][i];
        long double newIm = detRe * im[i][i] + detIm * re[i][i];
        detRe = newRe;
        detIm = newIm;
    }

    const float maxFloat = 3.402823466e38f;
    if (!isfinite(detRe) || !isfinite(detIm)) return false;
    if (fabs(detRe) > maxFloat || fabs(detIm) > maxFloat) return false;

    resReal = (float)detRe;
    resImag = (float)detIm;
    if (resReal == 0) resReal = 0;
    if (resImag == 0) resImag = 0;
    return true;
}

//complex division: (a + bi) / (c + di)
bool complexDiv(double a, double b, double c, double d, double& outRe, double& outIm) {
    double denom = c * c + d * d;
    if (denom == 0.0 || !isfinite(denom)) {
        return false; //division by zero
    }
    outRe = (a * c + b * d) / denom;
    outIm = (b * c - a * d) / denom;
    return isfinite(outRe) && isfinite(outIm);
}
//complex multiplication: (a + bi) * (c + di)
void complexMul(double a, double b, double c, double d, double& outRe, double& outIm) {
    outRe = a * c - b * d;
    outIm = a * d + b * c;
}

// Gauss-jordan elimination to find the matrix inverse
bool inverse(Matrix a, Matrix& result) {
    if (a.rows != a.cols || a.rows <= 0 || a.rows > 100) {
        return false;
    }
    int n = a.rows;
    double augRe[100][200];
    double augIm[100][200];

    //build augmented matrix [M | I]
    double rowScale[100];
    for (int i = 0; i < n; i++) {
        rowScale[i] = 0.0;
        for (int j = 0; j < n; j++) {
            augRe[i][j] = a.real[i][j];
            augIm[i][j] = a.imag[i][j];
            double entryMag = fabs(augRe[i][j]) + fabs(augIm[i][j]);
            if (entryMag > rowScale[i]) rowScale[i] = entryMag;

            if (i == j) {
                augRe[i][j + n] = 1;
                augIm[i][j + n] = 0;
            }
            else {
                augRe[i][j + n] = 0;
                augIm[i][j + n] = 0;
            }
        }
        if (rowScale[i] == 0.0) {
            return false; // zero row -> singular matrix
        }
    }
    for (int col = 0; col < n;col++) {
        //find a non-zero pivot row
        int pivotRow = -1;
        double bestMag = 0.0;
        for (int r = col; r < n; r++) {
            double mag = augRe[r][col] * augRe[r][col] + augIm[r][col] * augIm[r][col];
            if (mag > bestMag) {
                bestMag = mag;
                pivotRow = r;
            }
        }
        if (pivotRow == -1 || !isfinite(bestMag)) {
            return false; // singular matrix (no inverse)
        }
        double tol = rowScale[pivotRow] * 1e-11;
        if (bestMag <= tol * tol) {
            return false; // singular matrix (no inverse)
        }
        // swap rows if needed
        if (pivotRow != col) {
            for (int j = 0; j < 2 * n;j++) {
                double tmpRe = augRe[col][j];
                double tmpIm = augIm[col][j];
                augRe[col][j] = augRe[pivotRow][j];
                augIm[col][j] = augIm[pivotRow][j];
                augRe[pivotRow][j] = tmpRe;
                augIm[pivotRow][j] = tmpIm;

            }
            double tmpScale = rowScale[col];
            rowScale[col] = rowScale[pivotRow];
            rowScale[pivotRow] = tmpScale;
        }
        //Normalize the pivot row so the pivot becomes 1
        double pivRe = augRe[col][col];
        double pivIm = augIm[col][col];
        for (int j = 0;j < 2 * n;j++) {
            double newRe, newIm;
            if (!complexDiv(augRe[col][j], augIm[col][j], pivRe, pivIm, newRe, newIm)) {
                return false;
            }
            augRe[col][j] = newRe;
            augIm[col][j] = newIm;
        }

        //Eliminate all other rows in this column
        for (int r = 0;r < n;r++) {
            if (r == col) continue;

            double factorRe = augRe[r][col];
            double factorIm = augIm[r][col];

            for (int j = 0;j < 2 * n;j++) {
                double prodRe, prodIm;
                complexMul(factorRe, factorIm, augRe[col][j], augIm[col][j], prodRe, prodIm);
                augRe[r][j] -= prodRe;
                augIm[r][j] -= prodIm;
            }
        }
    }
    //copy the right half as the inverse matrix
    result.rows = n;
    result.cols = n;
    for (int i = 0;i < n;i++) {
        for (int j = 0;j < n;j++) {
            float rVal = (float)augRe[i][j + n];
            float iVal = (float)augIm[i][j + n];
            if (!isfinite(rVal) || !isfinite(iVal)) {
                return false;
            }
            result.real[i][j] = rVal;
            result.imag[i][j] = iVal;
        }
    }
    return true;
}

//matrix division: A / B = A * inverse(B)
bool divide(Matrix a, Matrix b, Matrix& result) {
    if (b.rows != b.cols || a.cols != b.rows) {
        return false;
    }

    Matrix invB;
    if (!inverse(b, invB)) {
        return false;
    }
    return multiply(a, invB, result);
}

int printError() {
    cout << "ERROR" << endl;
    return 0;
}

// The power must be a positive integer: digits only, up to 9 digits.
bool parsePower(string s, int& x) {
    if (s.size() == 0 || s.size() > 9) return false;
    for (int k = 0; k < (int)s.size(); k++)
        if (s[k] < '0' || s[k] > '9') return false;
    x = atoi(s.c_str());
    return x > 0;
}

int main() {
    string line;
    Matrix a, b, result;

    // 1. Read the first matrix.
    getline(cin, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (!parseMatrix(line, a)) return printError();

    // 2. Read the operator.
    getline(cin, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.size() != 1) return printError();
    char op = line[0];

    // 3. Read the second input if needed, then calculate.
    bool ok = false;
    if (op == '+' || op == '-' || op == '*' || op == '/') {
        getline(cin, line);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!parseMatrix(line, b)) return printError();
        if (op == '+') ok = add(a, b, result);
        if (op == '-') ok = subtract(a, b, result);
        if (op == '*') ok = multiply(a, b, result);
        if (op == '/') ok = divide(a, b, result);
    }
    else if (op == '^') {
        int x = 0;
        getline(cin, line);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        ok = parsePower(line, x) && power(a, x, result);
    }
    else if (op == 'T') {
        result = transpose(a);
        ok = true;
    }
    else if (op == 'I') {
        ok = inverse(a, result);
    }
    else if (op == 'D') {
        float re, im;
        if (!determinant(a, re, im)) return printError();
        cout << formatComplex(re, im) << endl;
        return 0;
    }

    // 4. Print the result.
    if (!ok) return printError();
    printMatrix(result);
    return 0;
}
