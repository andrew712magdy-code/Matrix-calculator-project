#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <iostream>
#include <cmath>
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

// Round only for display. Keep the original matrix entries unchanged.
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

// Use the same text for printing the matrix and checking the test output.
string matrixText(const Matrix &m) {
    string text = "[";
    for (int i = 0; i < m.rows; i++) {
        if (i > 0) text += ";";
        for (int j = 0; j < m.cols; j++) {
            if (j > 0) text += " ";
            text += formatComplex(m.real[i][j], m.imag[i][j]);
        }
    }
    return text + "]";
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

// Test code only. Keep the calculator's main separate.
bool report(int number, string name, string input, string expected,
            string calculated, bool valuesCorrect) {
    cout << "Test " << number << " - " << name << endl;
    cout << "  Input       " << input << endl;
    cout << "  Expected    " << expected << endl;
    cout << "  Calculated  " << calculated << endl;
    if (valuesCorrect && calculated == expected) {
        cout << "  Result      PASS" << endl << endl;
        return true;
    }
    cout << "  Result      FAIL" << endl;
    if (!valuesCorrect) cout << "  Check dimensions or unrounded entries." << endl;
    cout << endl;
    return false;
}

bool testTranspose(int number, string name, const Matrix &a, string expected) {
    Matrix t = transpose(a);
    bool correct = (t.rows == a.cols && t.cols == a.rows);

    // A transpose just copies values, so we can check them exactly.
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            if (t.real[j][i] != a.real[i][j] || t.imag[j][i] != a.imag[i][j]) {
                correct = false;
            }
        }
    }

    // Describe the large test instead of printing 10,000 entries.
    if (a.rows == 100 && a.cols == 100) {
        string input = "100 x 100, top right = 7-2i, all others zero  T";
        string calculated = "100 x 100, bottom left = ";
        calculated += formatComplex(t.real[99][0], t.imag[99][0]);
        calculated += ", all others zero";
        if (!correct) calculated = "Unexpected dimensions or entries";
        return report(number, name, input, expected, calculated, correct);
    }
    return report(number, name, matrixText(a) + "  T", expected, matrixText(t), correct);
}

int main() {
    int passed = 0;
    const int total = 9;
    Matrix a = {};
    cout << "Task 2 - Transpose and formatting tests" << endl << endl;

    // Example 3 from the project.
    a.rows = 2;
    a.cols = 2;
    a.real[0][0] = 1;
    a.real[0][1] = -2.5f;
    a.real[1][0] = 4;
    a.real[1][1] = 5.2f;
    if (testTranspose(1, "PDF example 3", a, "[1 4;-2.5 5.2]")) passed++;

    a = Matrix();
    a.rows = 2;
    a.cols = 3;
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            a.real[i][j] = (float)(i * 3 + j + 1);
        }
    }
    if (testTranspose(2, "Rectangular matrix", a, "[1 4;2 5;3 6]")) passed++;

    a = Matrix();
    a.rows = 2;
    a.cols = 2;
    a.real[0][0] = 3;
    a.imag[0][0] = 2;
    a.imag[0][1] = -1;
    a.real[1][0] = 4;
    a.imag[1][0] = -3;
    a.imag[1][1] = 1;
    if (testTranspose(3, "Complex matrix", a, "[3+2i 4-3i;-i i]")) passed++;

    a = Matrix();
    a.rows = 1;
    a.cols = 3;
    a.real[0][0] = -5;
    a.real[0][2] = 8;
    if (testTranspose(4, "Row to column", a, "[-5;0;8]")) passed++;

    a = Matrix();
    a.rows = 3;
    a.cols = 1;
    a.real[0][0] = 2;
    a.imag[1][0] = 1;
    a.real[2][0] = -3;
    if (testTranspose(5, "Column to row", a, "[2 i -3]")) passed++;

    if (report(6, "Complex formatting", "3 + 2i", "3+2i",
               formatComplex(3, 2), true)) passed++;
    if (report(7, "Four decimal places", "0.342105", "0.3421",
               formatFloat(0.342105f), true)) passed++;
    if (report(8, "Avoid negative zero", "-0.000001", "0",
               formatFloat(-0.000001f), true)) passed++;

    a = Matrix();
    a.rows = 100;
    a.cols = 100;
    a.real[0][99] = 7;
    a.imag[0][99] = -2;
    if (testTranspose(9, "Maximum size", a,
                      "100 x 100, bottom left = 7-2i, all others zero")) passed++;

    cout << "Summary - " << passed << "/" << total << " passed, "
         << total - passed << " failed." << endl;
    if (passed == total) return 0;
    return 1;
}
