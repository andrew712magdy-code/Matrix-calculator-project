#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <string>
using namespace std;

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

string formatResultPart(float value) {
    double rounded = round(value * 10000.0) / 10000.0;
    if (rounded == 0) return "0";

    string text = to_string(rounded);
    while (text.back() == '0') {
        text.pop_back();
    }
    if (text.back() == '.') text.pop_back();
    return text;
}

string resultText(bool valid, float re, float im) {
    if (!valid) return "ERROR";

    string realPart = formatResultPart(re);
    string imagPart = formatResultPart(im);
    if (imagPart == "0") return realPart;
    if (realPart == "0") return imagPart + "i";
    if (im > 0) return realPart + "+" + imagPart + "i";
    return realPart + imagPart + "i";
}

bool isIdentity(Matrix &a) {
    if (a.rows != a.cols) return false;
    for (int r = 0; r < a.rows; r++) {
        for (int c = 0; c < a.cols; c++) {
            float expected = 0;
            if (r == c) expected = 1;
            if (a.real[r][c] != expected || a.imag[r][c] != 0) return false;
        }
    }
    return true;
}

void showInput(Matrix &a) {
    const bool printAllEntries = false;
    if (!printAllEntries && a.rows == 100 && isIdentity(a)) {
        cout << "100 x 100 identity matrix (1 on the diagonal, 0 elsewhere)";
        return;
    }

    cout << "[";
    for (int r = 0; r < a.rows; r++) {
        if (r > 0) cout << ";";
        for (int c = 0; c < a.cols; c++) {
            if (c > 0) cout << " ";
            float re = a.real[r][c];
            float im = a.imag[r][c];
            if (re != 0 || im == 0) cout << re;
            if (re != 0 && im > 0) cout << "+";
            if (im != 0) cout << im << "i";
        }
    }
    cout << "]";
}

bool runTest(int number, string name, Matrix &a, bool expectValid,
             float expectedRe, float expectedIm) {
    float re = 0, im = 0;
    bool valid = determinant(a, re, im);

    bool passed = (valid == expectValid);
    if (valid && expectValid) {
        passed = fabs(re - expectedRe) < 0.00001f &&
                 fabs(im - expectedIm) < 0.00001f;
    }

    cout << "Test " << number << " - " << name << endl;
    cout << "  Input       ";
    showInput(a);
    cout << "  D" << endl;
    cout << "  Expected    " << resultText(expectValid, expectedRe, expectedIm) << endl;
    cout << "  Calculated  " << resultText(valid, re, im) << endl;
    if (passed) {
        cout << "  Result      PASS" << endl;
    } else {
        cout << "  Result      FAIL" << endl;
        if (valid && expectValid) {
            cout << "  Difference  Real " << re - expectedRe
                 << ", imaginary " << im - expectedIm << endl;
        }
    }
    cout << endl;
    return passed;
}

int main() {
    Matrix a = {};
    int passed = 0;
    const int total = 9;
    cout << "Task 5 - Determinant tests" << endl << endl;

    a.rows = 2;
    a.cols = 2;
    a.real[0][0] = 1;
    a.real[0][1] = -2.5f;
    a.real[1][0] = 4;
    a.real[1][1] = 5.2f;
    if (runTest(1, "Decimal matrix (PDF example 4)", a, true, 15.2f, 0)) passed++;

    a.cols = 3;
    a.real[0][2] = 10;
    a.real[1][2] = 12;
    if (runTest(2, "Non-square matrix (PDF example 7)", a, false, 0, 0)) passed++;

    a.cols = 2;
    a.real[0][1] = 2;
    a.real[1][0] = 3;
    a.real[1][1] = 4;
    if (runTest(3, "Row swap", a, true, -2, 0)) passed++;

    a.imag[1][0] = 4;
    if (runTest(4, "Complex pivot", a, true, -2, -8)) passed++;

    a.imag[1][0] = 0;
    a.real[1][0] = 2;
    if (runTest(5, "Singular matrix", a, true, 0, 0)) passed++;

    a.real[0][0] = 1e9f;
    a.real[0][1] = 1e9f;
    a.real[1][0] = 1e9f;
    a.real[1][1] = 1e9f;
    a.imag[1][1] = 1e-9f;
    if (runTest(6, "Small imaginary part", a, true, 0, 1)) passed++;

    a = Matrix();
    a.rows = 3;
    a.cols = 3;
    a.real[0][1] = 2;
    a.real[0][2] = 1;
    a.real[1][0] = 1;
    a.real[1][2] = 3;
    a.real[2][0] = 4;
    a.real[2][1] = 5;
    a.real[2][2] = 6;
    if (runTest(7, "3 x 3 matrix", a, true, 17, 0)) passed++;

    a = Matrix();
    a.rows = 2;
    a.cols = 2;
    a.real[0][0] = 1e20f;
    a.real[1][1] = 1e20f;
    if (runTest(8, "Float overflow", a, false, 0, 0)) passed++;

    a.rows = 100;
    a.cols = 100;
    for (int i = 0; i < 100; i++) {
        a.real[i][i] = 1;
    }
    if (runTest(9, "100 x 100 identity matrix", a, true, 1, 0)) passed++;

    cout << "Summary - " << passed << "/" << total << " passed, "
         << total - passed << " failed." << endl;
    if (passed == total) return 0;
    return 1;
}