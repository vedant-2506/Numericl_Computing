#include "../Include/NC.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

int main()
{
    try
    {
        NC nc;

        Complex first = nc.makeComplex(3.0f, 4.0f);
        if (abs(first.norm() - 5.0f) > 1e-6f)
            throw runtime_error("Complex facade check failed.");

        const double derivative = nc.differentiation().centralDifference(
            [](double x) { return x * x; }, 2.0, 1e-5);
        if (abs(derivative - 4.0) > 1e-8)
            throw runtime_error("Differentiation facade check failed.");

        const GivensRotationResult givens = nc.givensRotation().process(
            "Input/Linear_Algebra/givens_rotation_3x3.txt", "/tmp/nc_link_smoke_givens.txt");
        for (size_t row = 1; row < givens.matrixDimension; ++row)
            for (size_t column = 0; column < row; ++column)
                if (abs(givens.upperTriangularMatrix[row][column]) > 1e-12)
                    throw runtime_error("Givens facade check failed.");

        const PowerMethodResult power = nc.powerMethod().process(
            "Eigenvalue_Methods/power_method_matrix_3x3.txt", 1e-8, 1000);
        if (!power.converged || abs(power.eigenvalue - 4.0) > 1e-6)
            throw runtime_error("Power Method facade check failed.");

        const JacobiMethodResult jacobi = nc.jacobiEigenvalueMethod().process(
            "Eigenvalue_Methods/jacobi_symmetric_matrix_3x3.txt", 1e-10, 1000);
        if (!jacobi.converged || jacobi.eigenvalues.size() != 3)
            throw runtime_error("Jacobi eigenvalue facade check failed.");

        cout << "Static/shared NC facade smoke checks passed.\n";
    }
    catch (const exception &error)
    {
        cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}