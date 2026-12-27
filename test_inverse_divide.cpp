#include <iostream>
#include <cmath>
using namespace std;

#ifdef _MSC_VER
#pragma comment(linker, "/STACK:16777216")
#endif


// same matrix class used across the project
class Matrix {
public:
	int rows;
	int cols;
	float real[100][100];
	float imag[100][100];
};

//complex division: (a + bi) / (c + di)
bool complexDiv(float a, float b, float c, float d, float& outRe, float& outIm) {
	float denom = c * c + d * d;
	if (denom < 1e-9f) {
		return false; //division by zero
	}
	outRe = (a * c + b * d) / denom;
	outIm = (b * c - a * d) / denom;
	return true;
}
//complex multiplication: (a + bi) * (c + di)
void complexMul(float a, float b, float c, float d, float& outRe, float& outIm) {
	outRe = a * c - b * d;
	outIm = a * d + b * c;
}

// temporary multiply helper for standalone testing
// remove this when merging with task 4 multiply function
Matrix multiply(Matrix a, Matrix b, bool& ok) {
	Matrix res;
	ok = true;
	if (a.cols != b.rows || a.rows <= 0 || b.cols <= 0) {
		ok = false;
		return res;
	}
	res.rows = a.rows;
	res.cols = b.cols;

	for (int i = 0; i < res.rows; i++) {
		for (int j = 0; j < res.cols; j++) {
			res.real[i][j] = 0;
			res.imag[i][j] = 0;
			for (int k = 0; k < a.cols; k++) {
				float pRe, pIm;
				complexMul(a.real[i][k], a.imag[i][k], b.real[k][j], b.imag[k][j], pRe, pIm);
				res.real[i][j] += pRe;
				res.imag[i][j] += pIm;
			}
		}
	}
	return res;
}
// Gauss-jordan elimination to find the matrix inverse
Matrix inverse(Matrix m, bool& ok) {
	Matrix inv;
	ok = true;

	if (m.rows != m.cols || m.rows <= 0 || m.rows > 100) {
		ok = false;
		return inv;
	}
	int n = m.rows;
	static float augRe[100][200];
	static float augIm[100][200];

	//build augmented matrix [M | I]
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			augRe[i][j] = m.real[i][j];
			augIm[i][j] = m.imag[i][j];

			if (i == j) {
				augRe[i][j + n] = 1;
				augIm[i][j + n] = 0;
			} else {
				augRe[i][j + n] = 0;
				augIm[i][j + n] = 0;
			}
		}
	}
	for (int col = 0; col < n;col++) {
		//find a non-zero pivot row
		int pivotRow = -1;
		float bestMag = 1e-9f;
		for (int r = col; r < n; r++) {
			float mag = augRe[r][col] * augRe[r][col] + augIm[r][col] * augIm[r][col];
			if (mag > bestMag) {
				bestMag = mag;
				pivotRow = r;
			}
		}
		if (pivotRow == -1) {
			ok = false; // singular matrix (no inverse)
			return inv;
		 }
		// swap rows if needed
		if (pivotRow != col) {
			for (int j = 0; j < 2 * n;j++) {
				float tmpRe = augRe[col][j];
				float tmpIm = augIm[col][j];
				augRe[col][j] = augRe[pivotRow][j];
				augIm[col][j] = augIm[pivotRow][j];
				augRe[pivotRow][j] = tmpRe;
				augIm[pivotRow][j] = tmpIm;

			}
		}
		//Normalize the pivot row so the pivot becomes 1
		float pivRe = augRe[col][col];
		float pivIm = augIm[col][col];
		for (int j = 0;j < 2 * n;j++) {
			float newRe, newIm;
			if (!complexDiv(augRe[col][j], augIm[col][j], pivRe, pivIm, newRe, newIm)) {
				ok = false;
				return inv;
			}
			augRe[col][j] = newRe;
			augIm[col][j] = newIm;
		}
		 
		//Eliminate all other rows in this column
		for (int r = 0;r < n;r++) {
			if (r == col) continue;

			float factorRe = augRe[r][col];
			float factorIm = augIm[r][col];

			for (int j = 0;j < 2 * n;j++) {
				float prodRe, prodIm;
				complexMul(factorRe, factorIm, augRe[col][j], augIm[col][j], prodRe, prodIm);
				augRe[r][j] -= prodRe;
				augIm[r][j] -= prodIm;
			}
		}
	}
	//copy the right half as the inverse matrix
	inv.rows = n;
	inv.cols = n;
	for (int i = 0;i < n;i++) {
		for (int j = 0;j < n;j++) {
			inv.real[i][j] = augRe[i][j + n];
			inv.imag[i][j] = augIm[i][j + n];
		}
	}
	return inv;
}

//matrix division: A / B = A * inverse(B)
Matrix divide(Matrix a, Matrix b, bool& ok) {
	Matrix res;
	ok = true;

	if (b.rows != b.cols || a.cols != b.rows) {
		ok = false;
		return res;
	}

	bool invOk = false;
	Matrix invB = inverse(b, invOk);
	if (!invOk) {
		ok = false;
		return res;
	}
	bool mulOk = false;
	res = multiply(a, invB, mulOk);
	if (!mulOk) {
		ok = false;
	}
	return res;
}

// tests inverse and divide with real, complex, singular, and non-square cases
void testInverseDivide() {
	static Matrix A, B, C, D, singular, nonSquare, res;
	bool ok;
	float eps = 1e-3f;

	// A = [1 2;3 4]
	A.rows = 2; A.cols = 2;
	A.real[0][0] = 1; A.real[0][1] = 2;
	A.real[1][0] = 3; A.real[1][1] = 4;
	A.imag[0][0] = 0; A.imag[0][1] = 0;
	A.imag[1][0] = 0; A.imag[1][1] = 0;

	// Test 1: inverse of A should be [-2 1;1.5 -0.5]
	res = inverse(A, ok);
	if (ok &&
		fabs(res.real[0][0] - (-2.0f)) < eps &&
		fabs(res.real[0][1] - 1.0f) < eps &&
		fabs(res.real[1][0] - 1.5f) < eps &&
		fabs(res.real[1][1] - (-0.5f)) < eps)
		cout << "Test 1 (inverse real 2x2): PASS" << endl;
	else
		cout << "Test 1 (inverse real 2x2): FAIL" << endl;

	// B = [5 6;7 8]
	B.rows = 2; B.cols = 2;
	B.real[0][0] = 5; B.real[0][1] = 6;
	B.real[1][0] = 7; B.real[1][1] = 8;
	B.imag[0][0] = 0; B.imag[0][1] = 0;
	B.imag[1][0] = 0; B.imag[1][1] = 0;

	// Test 2: A / B should be [3 -2;2 -1]
	res = divide(A, B, ok);
	if (ok &&
		fabs(res.real[0][0] - 3.0f) < eps &&
		fabs(res.real[0][1] - (-2.0f)) < eps &&
		fabs(res.real[1][0] - 2.0f) < eps &&
		fabs(res.real[1][1] - (-1.0f)) < eps)
		cout << "Test 2 (divide real 2x2): PASS" << endl;
	else
		cout << "Test 2 (divide real 2x2): FAIL" << endl;

	// Test 3: complex division [-5+10i] / [3+4i] should be [1+2i]
	C.rows = 1; C.cols = 1;
	C.real[0][0] = -5; C.imag[0][0] = 10;
	D.rows = 1; D.cols = 1;
	D.real[0][0] = 3; D.imag[0][0] = 4;

	res = divide(C, D, ok);
	if (ok &&
		fabs(res.real[0][0] - 1.0f) < eps &&
		fabs(res.imag[0][0] - 2.0f) < eps)
		cout << "Test 3 (divide complex 1x1): PASS" << endl;
	else
		cout << "Test 3 (divide complex 1x1): FAIL" << endl;

	// Test 4: singular matrix [1 2;2 4] has no inverse -> ERROR
	singular.rows = 2; singular.cols = 2;
	singular.real[0][0] = 1; singular.real[0][1] = 2;
	singular.real[1][0] = 2; singular.real[1][1] = 4;
	singular.imag[0][0] = 0; singular.imag[0][1] = 0;
	singular.imag[1][0] = 0; singular.imag[1][1] = 0;

	res = inverse(singular, ok);
	if (!ok)
		cout << "Test 4 (inverse singular): ERROR" << endl;
	else
		cout << "Test 4 (inverse singular): FAIL" << endl;

	// Test 5: non-square matrix [1 2 3;4 5 6] has no inverse -> ERROR
	nonSquare.rows = 2; nonSquare.cols = 3;
	nonSquare.real[0][0] = 1; nonSquare.real[0][1] = 2; nonSquare.real[0][2] = 3;
	nonSquare.real[1][0] = 4; nonSquare.real[1][1] = 5; nonSquare.real[1][2] = 6;
	nonSquare.imag[0][0] = 0; nonSquare.imag[0][1] = 0; nonSquare.imag[0][2] = 0;
	nonSquare.imag[1][0] = 0; nonSquare.imag[1][1] = 0; nonSquare.imag[1][2] = 0;

	res = inverse(nonSquare, ok);
	if (!ok)
		cout << "Test 5 (inverse non-square): ERROR" << endl;
	else
		cout << "Test 5 (inverse non-square): FAIL" << endl;
}

int main() {
	testInverseDivide();
	return 0;
}