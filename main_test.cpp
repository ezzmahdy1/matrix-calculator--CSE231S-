#include <iostream>
#include <vector>
#include <complex>
#include <cmath>
#include <functional>
#include <string>
#include <exception>
#include <algorithm>

#include "IOvalidation.h"
#include "multPow.h"
#include "detTranspose.h"
#include "addSub.h"
#include "invDiv.h"

using namespace std;
using mat = vector<vector<complex<float>>>;

int passed = 0;
int failed = 0;
int total = 0;

const float EPS = 1e-3f;

// Compare complex numbers
bool closeComplex(complex<float> a, complex<float> b) {
    return abs(a - b) <= EPS * max(1.0f, max(abs(a), abs(b)));
}

// Compare matrices
bool closeMatrix(const mat& a, const mat& b) {
    if (a.size() != b.size())
        return false;

    for (size_t i = 0; i < a.size(); i++) {
        if (a[i].size() != b[i].size())
            return false;

        for (size_t j = 0; j < a[i].size(); j++) {
            if (!closeComplex(a[i][j], b[i][j]))
                return false;
        }
    }

    return true;
}

// Matrix helper
mat M(initializer_list<initializer_list<complex<float>>> rows) {
    mat result;

    for (const auto& row : rows) {
        result.push_back(vector<complex<float>>(row));
    }

    return result;
}

// Test runner
void test(string name, function<bool()> check) {
    total++;

    try {
        if (check()) {
            passed++;
            cout << "[PASS] " << name << endl;
        }
        else {
            failed++;
            cout << "[FAIL] " << name << endl;
        }
    }
    catch (const exception& e) {
        failed++;
        cout << "[FAIL] " << name
             << " | Exception: " << e.what() << endl;
    }
    catch (...) {
        failed++;
        cout << "[FAIL] " << name
             << " | Unknown exception" << endl;
    }
}

int main() {

    cout << "\n========== MATRIX CALCULATIONS TESTS ==========\n\n";

    // ================= ADDITION =================

    test("Add 1x1 matrices", [] {
        return closeMatrix(
            addMat(M({{2}}), M({{3}})),
            M({{5}})
        );
    });

    test("Add 2x2 matrices", [] {
        return closeMatrix(
            addMat(M({{1,2},{3,4}}), M({{5,6},{7,8}})),
            M({{6,8},{10,12}})
        );
    });

    test("Add negative values", [] {
        return closeMatrix(
            addMat(M({{-1,-2},{-3,-4}}), M({{2,3},{4,5}})),
            M({{1,1},{1,1}})
        );
    });

    test("Add zero matrix", [] {
        return closeMatrix(
            addMat(M({{1,2},{3,4}}), M({{0,0},{0,0}})),
            M({{1,2},{3,4}})
        );
    });

    test("Add identity matrix", [] {
        return closeMatrix(
            addMat(M({{1,2},{3,4}}), M({{1,0},{0,1}})),
            M({{2,2},{3,5}})
        );
    });

    test("Add decimals", [] {
        return closeMatrix(
            addMat(M({{1.25f,2.5f}}), M({{0.75f,-1.5f}})),
            M({{2,1}})
        );
    });

    test("Add complex numbers", [] {
        return closeMatrix(
            addMat(M({{{1,2},{3,-1}}}), M({{{2,-2},{-1,4}}})),
            M({{{3,0},{2,3}}})
        );
    });

    test("Add 3x3 matrices", [] {
        return closeMatrix(
            addMat(
                M({{1,2,3},{4,5,6},{7,8,9}}),
                M({{9,8,7},{6,5,4},{3,2,1}})
            ),
            M({{10,10,10},{10,10,10},{10,10,10}})
        );
    });

    // ================= SUBTRACTION =================

    test("Subtract identical matrices", [] {
        return closeMatrix(
            subtractMat(M({{1,2},{3,4}}), M({{1,2},{3,4}})),
            M({{0,0},{0,0}})
        );
    });

    test("Subtract 1x1", [] {
        return closeMatrix(
            subtractMat(M({{9}}), M({{4}})),
            M({{5}})
        );
    });

    test("Subtract negative values", [] {
        return closeMatrix(
            subtractMat(M({{1,-2},{3,-4}}), M({{-1,2},{-3,4}})),
            M({{2,-4},{6,-8}})
        );
    });

    test("Subtract zero matrix", [] {
        return closeMatrix(
            subtractMat(M({{5,6},{7,8}}), M({{0,0},{0,0}})),
            M({{5,6},{7,8}})
        );
    });

    test("Subtract identity", [] {
        return closeMatrix(
            subtractMat(M({{2,3},{4,5}}), M({{1,0},{0,1}})),
            M({{1,3},{4,4}})
        );
    });

    test("Subtract decimals", [] {
        return closeMatrix(
            subtractMat(M({{2.5f,1.25f}}), M({{1.5f,0.25f}})),
            M({{1,1}})
        );
    });

    test("Subtract complex values", [] {
        return closeMatrix(
            subtractMat(M({{{3,2},{1,-4}}}), M({{{1,1},{2,3}}})),
            M({{{2,1},{-1,-7}}})
        );
    });

    test("Subtract 3x3 matrices", [] {
        return closeMatrix(
            subtractMat(
                M({{9,8,7},{6,5,4},{3,2,1}}),
                M({{1,2,3},{4,5,6},{7,8,9}})
            ),
            M({{8,6,4},{2,0,-2},{-4,-6,-8}})
        );
    });

    // ================= MULTIPLICATION =================

    test("Multiply 1x1", [] {
        return closeMatrix(
            multiplyMatrix(M({{3}}), M({{4}})),
            M({{12}})
        );
    });

    test("Multiply by identity", [] {
        return closeMatrix(
            multiplyMatrix(M({{1,2},{3,4}}), M({{1,0},{0,1}})),
            M({{1,2},{3,4}})
        );
    });

    test("Identity times matrix", [] {
        return closeMatrix(
            multiplyMatrix(M({{1,0},{0,1}}), M({{5,6},{7,8}})),
            M({{5,6},{7,8}})
        );
    });

    test("Multiply 2x2 matrices", [] {
        return closeMatrix(
            multiplyMatrix(M({{1,2},{3,4}}), M({{5,6},{7,8}})),
            M({{19,22},{43,50}})
        );
    });

    test("Multiply 2x3 by 3x2", [] {
        return closeMatrix(
            multiplyMatrix(
                M({{1,2,3},{4,5,6}}),
                M({{7,8},{9,10},{11,12}})
            ),
            M({{58,64},{139,154}})
        );
    });

    test("Multiply by zero matrix", [] {
        return closeMatrix(
            multiplyMatrix(M({{1,2},{3,4}}), M({{0,0},{0,0}})),
            M({{0,0},{0,0}})
        );
    });

    test("Multiply diagonal matrices", [] {
        return closeMatrix(
            multiplyMatrix(M({{2,0},{0,3}}), M({{4,0},{0,5}})),
            M({{8,0},{0,15}})
        );
    });

    test("Multiply negative values", [] {
        return closeMatrix(
            multiplyMatrix(M({{-1,2},{3,-4}}), M({{2,1},{-1,3}})),
            M({{-4,5},{10,-9}})
        );
    });

    test("Multiply decimals", [] {
        return closeMatrix(
            multiplyMatrix(M({{0.5f,1.5f}}), M({{2},{4}})),
            M({{7}})
        );
    });

    test("Multiply complex 1x1", [] {
        return closeMatrix(
            multiplyMatrix(M({{{1,2}}}), M({{{3,-1}}})),
            M({{{5,5}}})
        );
    });

    test("Multiply complex by identity", [] {
        return closeMatrix(
            multiplyMatrix(
                M({{{1,1},{2,0}}}),
                M({{1,0},{0,1}})
            ),
            M({{{1,1},{2,0}}})
        );
    });

    // ================= TRANSPOSE =================

    test("Transpose 1x1", [] {
        return closeMatrix(transpose(M({{7}})), M({{7}}));
    });

    test("Transpose 2x2", [] {
        return closeMatrix(
            transpose(M({{1,2},{3,4}})),
            M({{1,3},{2,4}})
        );
    });

    test("Transpose 2x3", [] {
        return closeMatrix(
            transpose(M({{1,2,3},{4,5,6}})),
            M({{1,4},{2,5},{3,6}})
        );
    });

    test("Transpose 3x2", [] {
        return closeMatrix(
            transpose(M({{1,2},{3,4},{5,6}})),
            M({{1,3,5},{2,4,6}})
        );
    });

    test("Transpose row vector", [] {
        return closeMatrix(
            transpose(M({{1,2,3,4}})),
            M({{1},{2},{3},{4}})
        );
    });

    test("Transpose column vector", [] {
        return closeMatrix(
            transpose(M({{1},{2},{3}})),
            M({{1,2,3}})
        );
    });

    test("Transpose zero matrix", [] {
        return closeMatrix(
            transpose(M({{0,0},{0,0},{0,0}})),
            M({{0,0,0},{0,0,0}})
        );
    });

    test("Transpose complex matrix", [] {
        return closeMatrix(
            transpose(M({{{1,2},{3,-1}}})),
            M({{{1,2}},{{3,-1}}})
        );
    });

    // ================= DETERMINANT =================

    test("Determinant 1x1", [] {
        return closeComplex(determinant(M({{5}})), complex<float>(5,0));
    });

    test("Determinant identity 2x2", [] {
        return closeComplex(determinant(M({{1,0},{0,1}})), complex<float>(1,0));
    });

    test("Determinant 2x2", [] {
        return closeComplex(determinant(M({{1,2},{3,4}})), complex<float>(-2,0));
    });

    test("Determinant singular 2x2", [] {
        return closeComplex(determinant(M({{1,2},{2,4}})), complex<float>(0,0));
    });

    test("Determinant diagonal 3x3", [] {
        return closeComplex(determinant(M({{2,0,0},{0,3,0},{0,0,4}})), complex<float>(24,0));
    });

    test("Determinant triangular 3x3", [] {
        return closeComplex(determinant(M({{1,2,3},{0,4,5},{0,0,6}})), complex<float>(24,0));
    });

    test("Determinant zero matrix", [] {
        return closeComplex(determinant(M({{0,0},{0,0}})), complex<float>(0,0));
    });

    test("Determinant negative result", [] {
        return closeComplex(determinant(M({{0,1},{1,0}})), complex<float>(-1,0));
    });

    test("Determinant complex 1x1", [] {
        return closeComplex(determinant(M({{{2,3}}})), complex<float>(2,3));
    });

    test("Determinant 3x3 known result", [] {
        return closeComplex(determinant(M({{1,2,3},{0,1,4},{5,6,0}})), complex<float>(1,0));
    });

    // ================= POWER =================

    test("Power exponent one", [] {
        return closeMatrix(
            powerMatrix(M({{2,3},{4,5}}), 1),
            M({{2,3},{4,5}})
        );
    });

    test("Power diagonal square", [] {
        return closeMatrix(
            powerMatrix(M({{2,0},{0,3}}), 2),
            M({{4,0},{0,9}})
        );
    });

    test("Power 2x2 square", [] {
        return closeMatrix(
            powerMatrix(M({{1,2},{3,4}}), 2),
            M({{7,10},{15,22}})
        );
    });

    test("Power identity", [] {
        return closeMatrix(
            powerMatrix(M({{1,0},{0,1}}), 5),
            M({{1,0},{0,1}})
        );
    });

    test("Power zero matrix", [] {
        return closeMatrix(
            powerMatrix(M({{0,0},{0,0}}), 3),
            M({{0,0},{0,0}})
        );
    });

    test("Power scalar matrix", [] {
        return closeMatrix(
            powerMatrix(M({{3}}), 4),
            M({{81}})
        );
    });

    test("Power upper triangular", [] {
        return closeMatrix(
            powerMatrix(M({{1,1},{0,1}}), 2),
            M({{1,2},{0,1}})
        );
    });

    // ================= INVERSE =================

    test("Inverse identity", [] {
        return closeMatrix(
            inverse(M({{1,0},{0,1}})),
            M({{1,0},{0,1}})
        );
    });

    test("Inverse 1x1", [] {
        return closeMatrix(inverse(M({{4}})), M({{0.25f}}));
    });

    test("Inverse 2x2", [] {
        return closeMatrix(
            inverse(M({{1,2},{3,4}})),
            M({{-2,1},{1.5f,-0.5f}})
        );
    });

    test("Inverse diagonal", [] {
        return closeMatrix(
            inverse(M({{2,0},{0,4}})),
            M({{0.5f,0},{0,0.25f}})
        );
    });

    test("Inverse fractional matrix", [] {
        return closeMatrix(
            inverse(M({{2,1},{1,1}})),
            M({{1,-1},{-1,2}})
        );
    });

    test("Inverse complex 1x1", [] {
        return closeMatrix(
            inverse(M({{{1,1}}})),
            M({{{0.5f,-0.5f}}})
        );
    });

    // ================= DIVISION =================
    // Assumes A / B means A * inverse(B).

    test("Divide by identity", [] {
        return closeMatrix(
            divide(M({{1,2},{3,4}}), M({{1,0},{0,1}})),
            M({{1,2},{3,4}})
        );
    });

    test("Divide 1x1", [] {
        return closeMatrix(
            divide(M({{8}}), M({{2}})),
            M({{4}})
        );
    });

    test("Divide by diagonal matrix", [] {
        return closeMatrix(
            divide(M({{2,4},{6,8}}), M({{2,0},{0,4}})),
            M({{1,1},{3,2}})
        );
    });

    test("Divide equal matrix by itself", [] {
        return closeMatrix(
            divide(M({{2,0},{0,2}}), M({{2,0},{0,2}})),
            M({{1,0},{0,1}})
        );
    });

    test("Divide complex scalar matrices", [] {
        return closeMatrix(
            divide(M({{{2,2}}}), M({{{1,1}}})),
            M({{{2,0}}})
        );
    });

    // ================= FINAL REPORT =================

    cout << "\n============================================\n";
    cout << "TOTAL TESTS : " << total << endl;
    cout << "PASSED      : " << passed << endl;
    cout << "FAILED      : " << failed << endl;

    if (failed == 0)
        cout << "STATUS      : ALL TESTS PASSED\n";
    else
        cout << "STATUS      : SOME TESTS FAILED\n";

    cout << "============================================\n";

    return failed == 0 ? 0 : 1;
}