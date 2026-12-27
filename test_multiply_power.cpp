#include <iomanip>
#include <sstream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <iostream>

using namespace std;

#ifdef _MSC_VER
#pragma comment(linker, "/STACK:16777216")
#endif

// Placeholder class Matrix
#ifndef MATRIX_DEFINED
#define MATRIX_DEFINED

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

#endif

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

bool matricesEqual(const Matrix &a, const Matrix &b, float eps = 1e-4f) {
    if (a.rows != b.rows || a.cols != b.cols) {
        return false;
    }
    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            if (fabs(a.real[i][j] - b.real[i][j]) > eps ||
                fabs(a.imag[i][j] - b.imag[i][j]) > eps) {
                return false;
            }
        }
    }
    return true;
}

void reportTest(const char *name, bool passed) {
    cout << (passed ? "PASS: " : "FAIL: ") << name << endl;
}

int main() {
    bool allPassed = true;

    // Shared example matrices from the project brief:
    // A = [1 2; 3 4], B = [5 6; 7 8]
    static Matrix A = {};
    A.rows = 2;
    A.cols = 2;
    A.real[0][0] = 1; A.real[0][1] = 2;
    A.real[1][0] = 3; A.real[1][1] = 4;

    static Matrix B = {};
    B.rows = 2;
    B.cols = 2;
    B.real[0][0] = 5; B.real[0][1] = 6;
    B.real[1][0] = 7; B.real[1][1] = 8;

    static Matrix result = {};

    // Test 1: A * B = [19 22; 43 50]
    static Matrix expectedAB = {};
    expectedAB.rows = 2;
    expectedAB.cols = 2;
    expectedAB.real[0][0] = 19; expectedAB.real[0][1] = 22;
    expectedAB.real[1][0] = 43; expectedAB.real[1][1] = 50;
    bool t1 = multiply(A, B, result) && matricesEqual(result, expectedAB);
    reportTest("multiply real 2x2 (A * B)", t1);
    allPassed = allPassed && t1;

    // Test 2: Complex (1+2i) * (3+4i) = -5+10i
    static Matrix C1 = {}, C2 = {}, expectedC = {};
    C1.rows = C1.cols = 1;
    C1.real[0][0] = 1; C1.imag[0][0] = 2;
    C2.rows = C2.cols = 1;
    C2.real[0][0] = 3; C2.imag[0][0] = 4;
    expectedC.rows = expectedC.cols = 1;
    expectedC.real[0][0] = -5; expectedC.imag[0][0] = 10;
    bool t2 = multiply(C1, C2, result) && matricesEqual(result, expectedC);
    reportTest("multiply complex (1+2i)*(3+4i)", t2);
    allPassed = allPassed && t2;

    // Test 3: Non-square (2x3) * (3x2) = [58 64; 139 154]
    static Matrix M1 = {}, M2 = {}, expectedM = {};
    M1.rows = 2; M1.cols = 3;
    M1.real[0][0] = 1; M1.real[0][1] = 2; M1.real[0][2] = 3;
    M1.real[1][0] = 4; M1.real[1][1] = 5; M1.real[1][2] = 6;
    M2.rows = 3; M2.cols = 2;
    M2.real[0][0] = 7;  M2.real[0][1] = 8;
    M2.real[1][0] = 9;  M2.real[1][1] = 10;
    M2.real[2][0] = 11; M2.real[2][1] = 12;
    expectedM.rows = 2; expectedM.cols = 2;
    expectedM.real[0][0] = 58;  expectedM.real[0][1] = 64;
    expectedM.real[1][0] = 139; expectedM.real[1][1] = 154;
    bool t3 = multiply(M1, M2, result) && matricesEqual(result, expectedM);
    reportTest("multiply non-square (2x3)*(3x2)", t3);
    allPassed = allPassed && t3;

    // Test 4: Aliasing safety multiply(A, B, A)
    static Matrix ACopy = A;
    bool t4 = multiply(ACopy, B, ACopy) && matricesEqual(ACopy, expectedAB);
    reportTest("multiply aliasing (result == a)", t4);
    allPassed = allPassed && t4;

    // Test 5: multiply incompatible dimensions (2x2 * 3x2 -> ERROR)
    bool t5 = !multiply(A, M2, result);
    reportTest("multiply error on incompatible sizes", t5);
    allPassed = allPassed && t5;

    // Test 6: power A^2 = [7 10; 15 22]
    static Matrix expectedA2 = {};
    expectedA2.rows = 2; expectedA2.cols = 2;
    expectedA2.real[0][0] = 7;  expectedA2.real[0][1] = 10;
    expectedA2.real[1][0] = 15; expectedA2.real[1][1] = 22;
    bool t6 = power(A, 2, result) && matricesEqual(result, expectedA2);
    reportTest("power A^2", t6);
    allPassed = allPassed && t6;

    // Test 7: power A^1 = A
    bool t7 = power(A, 1, result) && matricesEqual(result, A);
    reportTest("power A^1", t7);
    allPassed = allPassed && t7;

    // Test 8: power A^3 = [37 54; 81 118]
    static Matrix expectedA3 = {};
    expectedA3.rows = 2; expectedA3.cols = 2;
    expectedA3.real[0][0] = 37; expectedA3.real[0][1] = 54;
    expectedA3.real[1][0] = 81; expectedA3.real[1][1] = 118;
    bool t8 = power(A, 3, result) && matricesEqual(result, expectedA3);
    reportTest("power A^3", t8);
    allPassed = allPassed && t8;

    // Test 9: power complex (1+2i)^2 = -3+4i
    static Matrix expectedC2 = {};
    expectedC2.rows = expectedC2.cols = 1;
    expectedC2.real[0][0] = -3; expectedC2.imag[0][0] = 4;
    bool t9 = power(C1, 2, result) && matricesEqual(result, expectedC2);
    reportTest("power complex (1+2i)^2", t9);
    allPassed = allPassed && t9;

    // Test 10: power aliasing safety power(A, 2, A)
    static Matrix ACopy2 = A;
    bool t10 = power(ACopy2, 2, ACopy2) && matricesEqual(ACopy2, expectedA2);
    reportTest("power aliasing (result == a)", t10);
    allPassed = allPassed && t10;

    // Test 11: power error on non-square matrix
    bool t11 = !power(M1, 2, result);
    reportTest("power error on non-square matrix", t11);
    allPassed = allPassed && t11;

    // Test 12: power error on exp == 0
    bool t12 = !power(A, 0, result);
    reportTest("power error on exp == 0", t12);
    allPassed = allPassed && t12;

    // Test 13: power error on exp < 0
    bool t13 = !power(A, -2, result);
    reportTest("power error on exp < 0", t13);
    allPassed = allPassed && t13;

    // Test 14: error on invalid dimensions (0 or > 100)
    static Matrix bad = {};
    bad.rows = 101;
    bad.cols = 101;
    bool t14 = !multiply(bad, bad, result) && !power(bad, 2, result);
    reportTest("error on dimensions > 100", t14);
    allPassed = allPassed && t14;

    cout << "\nOverall: " << (allPassed ? "PASS" : "FAIL") << endl;
    return allPassed ? 0 : 1;
}
