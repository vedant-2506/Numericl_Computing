#include "../Numerical_Differentiation/Include/JacobiMethod.hpp"
#include "../Numerical_Differentiation/Include/PowerMethod.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

void verifyPowerMethod()
{
    PowerMethod method;
    const PowerMethodResult result = method.process(
        "Eigenvalue_Methods/power_method_matrix_3x3.txt", 1e-8, 1000);
    if (!result.converged || abs(result.eigenvalue - 4.0) > 1e-6)
        throw runtime_error("Power Method failed on the staged nested input path.");
}

void verifyJacobiMethod()
{
    JacobiMethod method;
    const JacobiMethodResult result = method.process(
        "Eigenvalue_Methods/jacobi_symmetric_matrix_3x3.txt", 1e-10, 1000);
    if (!result.converged || result.eigenvalues.size() != 3)
        throw runtime_error("Jacobi Method failed on the staged nested input path.");

    const vector<vector<double>> matrix{{4.0, 1.0, 1.0},
                                        {1.0, 3.0, 0.0},
                                        {1.0, 0.0, 2.0}};
    for (size_t pair = 0; pair < result.eigenvalues.size(); ++pair)
    {
        double residualNorm = 0.0;
        for (size_t row = 0; row < matrix.size(); ++row)
        {
            double residual = -result.eigenvalues[pair] * result.eigenvectors[pair][row];
            for (size_t column = 0; column < matrix.size(); ++column)
                residual += matrix[row][column] * result.eigenvectors[pair][column];
            residualNorm += residual * residual;
        }
        if (sqrt(residualNorm) > 1e-8)
            throw runtime_error("Jacobi Method eigenpair residual exceeds tolerance.");
    }
}

int main()
{
    try
    {
        verifyPowerMethod();
        verifyJacobiMethod();
    }
    catch (const exception &error)
    {
        cerr << error.what() << '\n';
        return 1;
    }

    cout << "Power and Jacobi nested-path checks passed.\n";
    return 0;
}