#include "Include/NC.hpp"
#include "Numerical_Differentiation/Include/NewtonInterpolation.hpp"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

namespace
{
double readNumber(const string &prompt)
{
    double value = 0.0;
    while (true)
    {
        cout << prompt << flush;
        if (cin >> value && isfinite(value))
            return value;

        cout << "Enter a finite numeric value.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

size_t readPointCount()
{
    long long count = 0;
    while (true)
    {
        cout << "Enter number of interpolation points (at least 2): " << flush;
        if (cin >> count && count >= 2)
            return static_cast<size_t>(count);

        cout << "The point count must be an integer of at least 2.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void runNewtonInterpolation(NC &nc)
{
    const size_t pointCount = readPointCount();
    vector<double> xValues(pointCount);
    vector<double> yValues(pointCount);
    for (size_t index = 0; index < pointCount; ++index)
    {
        xValues[index] = readNumber("x[" + to_string(index) + "]: ");
        yValues[index] = readNumber("f(x[" + to_string(index) + "]): ");
    }

    NewtonInterpolation interpolation = nc.makeNewtonInterpolation(xValues, yValues);
    const double query = readNumber("Query x: ");
    const InterpolationResult result = interpolation.buildResult({query});
    interpolation.writeResultsToFile(result);
    cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
    try
    {
        nc.graphHelper().generateInterpolationGraph(result);
    }
    catch (const exception &error)
    {
        cerr << "Graph generation failed: " << error.what() << '\n';
    }
}

void runDifferentiation(NC &nc, int choice)
{
    const double evaluationPoint = readNumber("Evaluation point x: ");
    MethodResult result;
    switch (choice)
    {
    case 21:
        result = nc.differentiation().processForwardDifference(evaluationPoint);
        break;
    case 22:
        result = nc.differentiation().processBackwardDifference(evaluationPoint);
        break;
    case 23:
        result = nc.differentiation().processCentralDifference(evaluationPoint);
        break;
    default:
        result = nc.richardsonExtrapolation().processRichardsonExtrapolation(evaluationPoint);
        break;
    }

    nc.differentiation().writeResultsToFile(result);
    cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
    nc.graphHelper().generateGraphs(result);
}

void runIntegration(NC &nc, int choice)
{
    if (choice == 26)
    {
        const TrapezoidalResult result = nc.trapezoidalRule().processTrapezoidalRule();
        nc.trapezoidalRule().writeResultsToFile(result);
        nc.graphHelper().generateTrapezoidalGraph(result);
        cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
    }
    else if (choice == 27)
    {
        const Simpsons13Result result = nc.simpsons13Rule().processSimpsons13Rule();
        nc.simpsons13Rule().writeResultsToFile(result);
        nc.graphHelper().generateSimpsons13Graph(result);
        nc.graphHelper().generateSimpsons13ErrorGraph(result);
        cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
    }
    else
    {
        const Simpsons38Result result = nc.simpsons38Rule().processSimpsons38Rule();
        nc.simpsons38Rule().writeResultsToFile(result);
        nc.graphHelper().generateSimpsons38Graph(result);
        nc.graphHelper().generateSimpsons38ErrorGraph(result);
        cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
    }
}

void printMenu()
{
    cout << "========================================\n"
         << "       NUMERICAL COMPUTING LIBRARY\n"
         << "========================================\n"
         << " 1. Bisection\n"
         << " 2. Newton-Raphson\n"
         << " 3. Fixed Point Iteration\n"
         << " 4. Matrix Addition\n"
         << " 5. Matrix Subtraction\n"
         << " 6. Matrix Multiplication\n"
         << " 7. Matrix Scalar Division\n"
         << " 8. Matrix Transpose\n"
         << " 9. Determinant\n"
         << "10. Gaussian Elimination with Pivoting\n"
         << "11. Gaussian Elimination without Pivoting\n"
         << "12. Doolittle LU\n"
         << "13. Crout LU\n"
         << "14. Cholesky Decomposition\n"
         << "15. Gauss-Jacobi Iteration\n"
         << "16. Gauss-Seidel Iteration\n"
         << "17. Gershgorin Circle Theorem\n"
         << "18. Lagrange Interpolation\n"
         << "19. Least Squares\n"
         << "20. Least Squares Parabola\n"
         << "21. Forward Difference\n"
         << "22. Backward Difference\n"
         << "23. Central Difference\n"
         << "24. Richardson Extrapolation\n"
         << "25. Newton Interpolation\n"
         << "26. Trapezoidal Rule\n"
         << "27. Simpson's 1/3 Rule\n"
         << "28. Simpson's 3/8 Rule\n"
         << "29. Power Method\n"
         << "30. Jacobi Eigenvalue Method\n"
         << "31. Givens Rotation\n"
         << " 0. Exit\n"
         << "Choice: " << flush;
}
}

int main()
{
    NC nc;
    printMenu();

    int choice = -1;
    if (!(cin >> choice))
    {
        cerr << "Invalid menu choice.\n";
        return 1;
    }

    try
    {
        switch (choice)
        {
        case 0:
            return 0;
        case 1:
            cout << "Approximate root = " << nc.bisection().solve() << '\n';
            break;
        case 2:
            cout << "Approximate root = " << nc.newtonRaphson().solve() << '\n';
            break;
        case 3:
            cout << "Approximate root = " << nc.fixedPoint().solve() << '\n';
            break;
        case 4: return nc.matrixWorkflow().runMatrixAddition();
        case 5: return nc.matrixWorkflow().runMatrixSubtraction();
        case 6: return nc.matrixWorkflow().runMatrixMultiplication();
        case 7: return nc.matrixWorkflow().runScalarDivision();
        case 8: return nc.matrixWorkflow().runTranspose();
        case 9: return nc.matrixWorkflow().runDeterminant();
        case 10: return nc.matrixWorkflow().runGaussianWithPivoting();
        case 11: return nc.matrixWorkflow().runGaussianWithoutPivoting();
        case 12: return nc.matrixWorkflow().runDoolittle();
        case 13: return nc.matrixWorkflow().runCrout();
        case 14: return nc.matrixWorkflow().runCholesky();
        case 15: return nc.matrixWorkflow().runGaussJacobi();
        case 16: return nc.matrixWorkflow().runGaussSeidel();
        case 17: return nc.matrixWorkflow().runEigenvalue();
        case 18: return nc.matrixWorkflow().runLagrange();
        case 19: return nc.matrixWorkflow().runLeastSquare();
        case 20: return nc.matrixWorkflow().runLeastSquareParabola();
        case 21:
        case 22:
        case 23:
        case 24:
            runDifferentiation(nc, choice);
            break;
        case 25:
            runNewtonInterpolation(nc);
            break;
        case 26:
        case 27:
        case 28:
            runIntegration(nc, choice);
            break;
        case 29:
        {
            string filename;
            cout << "Matrix path relative to Input/ (for example Eigenvalue_Methods/matrix_3x3.txt): " << flush;
            cin >> filename;
            const PowerMethodResult result = nc.powerMethod().process(filename);
            nc.powerMethod().writeResultsToFile(result);
            nc.graphHelper().generatePowerMethodGraph(result);
            cout << "[SUMMARY] " << result.status << '\n';
            break;
        }
        case 30:
        {
            string filename;
            cout << "Symmetric matrix path relative to Input/: " << flush;
            cin >> filename;
            const JacobiMethodResult result = nc.jacobiEigenvalueMethod().process(filename);
            nc.jacobiEigenvalueMethod().writeResultsToFile(result);
            nc.graphHelper().generateJacobiMethodGraph(result);
            cout << "[SUMMARY] " << result.status << '\n';
            break;
        }
        case 31:
        {
            string inputFile;
            cout << "Givens matrix input path: " << flush;
            cin >> inputFile;
            const GivensRotationResult result = nc.givensRotation().process(
                inputFile, "Output/Linear_Algebra/givens_rotation_result.txt");
            nc.givensRotation().writeResultsToFile(result);
            cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
            break;
        }
        default:
            cerr << "Choice must be between 0 and 31.\n";
            return 1;
        }
    }
    catch (const exception &error)
    {
        cerr << "Numerical method failed: " << error.what() << '\n';
        return 1;
    }

    return 0;
}