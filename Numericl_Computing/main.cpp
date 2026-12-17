#include "Include/Complex.hpp"
#include "Include/GivensRotation.hpp"
#include "Include/GraphHelper.hpp"
#include "Include/JacobiMethod.hpp"
#include "Include/LagrangeInterpolation.hpp"
#include "Include/MatrixUserWorkflow.hpp"
#include "Include/NewtonInterpolation.hpp"
#include "Include/PowerMethod.hpp"
#include "Include/RichardsonExtrapolation.hpp"
#include "Include/Root.hpp"
#include "Include/Simpsons13Rule.hpp"
#include "Include/Simpsons38Rule.hpp"
#include "Include/TrapezoidalRule.hpp"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

namespace
{
constexpr int EndOfInput = -1;

int readChoice(const std::string &prompt, int minimum, int maximum)
{
    while (true)
    {
        std::cout << prompt << std::flush;
        int choice = 0;
        if (std::cin >> choice)
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (choice >= minimum && choice <= maximum)
                return choice;

            std::cout << "Invalid choice. Enter a number from "
                      << minimum << " to " << maximum << ".\n";
            continue;
        }

        if (std::cin.eof())
            return EndOfInput;

        std::cout << "Invalid input. Please enter a whole number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

bool readFiniteNumber(const std::string &prompt, double &value)
{
    while (true)
    {
        std::cout << prompt << std::flush;
        if (std::cin >> value && std::isfinite(value))
            return true;

        if (std::cin.eof())
            return false;

        std::cout << "Invalid input. Please enter a finite number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

bool readComplexComponent(const std::string &prompt, float &value)
{
    double input = 0.0;
    while (readFiniteNumber(prompt, input))
    {
        if (std::abs(input) <= std::numeric_limits<float>::max())
        {
            value = static_cast<float>(input);
            return true;
        }
        std::cout << "Value is outside the range supported by Complex.\n";
    }
    return false;
}

bool readToken(const std::string &prompt, std::string &value)
{
    while (true)
    {
        std::cout << prompt << std::flush;
        if (std::cin >> value)
            return true;

        if (std::cin.eof())
            return false;

        std::cout << "Invalid input. Please enter a value.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

bool readPointCount(std::size_t &count)
{
    while (true)
    {
        std::cout << "Enter total number of data points (2-10000): " << std::flush;
        long long entered = 0;
        if (std::cin >> entered && entered >= 2 && entered <= 10000)
        {
            count = static_cast<std::size_t>(entered);
            return true;
        }

        if (std::cin.eof())
            return false;

        std::cout << "The number of data points must be between 2 and 10000.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

bool readYesNo(const std::string &prompt, bool &answer)
{
    while (true)
    {
        char input = '\0';
        std::cout << prompt << std::flush;
        if (!(std::cin >> input))
        {
            if (std::cin.eof())
                return false;

            std::cout << "Please enter y or n.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (input == 'y' || input == 'Y')
        {
            answer = true;
            return true;
        }
        if (input == 'n' || input == 'N')
        {
            answer = false;
            return true;
        }
        std::cout << "Please enter y or n.\n";
    }
}

void recoverInputAfterOperation()
{
    if (std::cin.fail())
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void displayComplex(const Complex &value)
{
    std::cout << value.real << " + (" << value.img << ")i\n";
}

bool complexMenu()
{
    while (true)
    {
        std::cout << "\n--- Complex Number Operations ---\n"
                  << "1. Addition\n"
                  << "2. Subtraction\n"
                  << "3. Multiplication\n"
                  << "4. Division\n"
                  << "5. Conjugate\n"
                  << "6. Norm\n"
                  << "0. Back\n";
        const int choice = readChoice("Enter your choice: ", 0, 6);
        if (choice == EndOfInput)
            return false;
        if (choice == 0)
            return true;

        float real1 = 0.0f;
        float imaginary1 = 0.0f;
        if (!readComplexComponent("Enter real part of the complex number: ", real1) ||
            !readComplexComponent("Enter imaginary part of the complex number: ", imaginary1))
            return false;

        Complex first(real1, imaginary1);
        if (choice <= 4)
        {
            float real2 = 0.0f;
            float imaginary2 = 0.0f;
            if (!readComplexComponent("Enter real part of the second complex number: ", real2) ||
                !readComplexComponent("Enter imaginary part of the second complex number: ", imaginary2))
                return false;

            Complex second(real2, imaginary2);
            if (choice == 4 && second.real == 0.0f && second.img == 0.0f)
            {
                std::cout << "Division error: cannot divide by zero.\n";
                continue;
            }

            Complex result;
            switch (choice)
            {
            case 1:
                result = first.add(second);
                std::cout << "Addition: ";
                break;
            case 2:
                result = first.subtract(second);
                std::cout << "Subtraction: ";
                break;
            case 3:
                result = first.multiply(second);
                std::cout << "Multiplication: ";
                break;
            default:
                result = first.divide(second);
                std::cout << "Division: ";
                break;
            }
            displayComplex(result);
        }
        else if (choice == 5)
        {
            std::cout << "Conjugate: ";
            displayComplex(first.conjugate());
        }
        else
        {
            std::cout << "Norm: " << first.norm() << '\n';
        }
    }
}

int runMatrixOperation(MatrixUserWorkflow &workflow, int choice)
{
    switch (choice)
    {
    case 1: return workflow.runMatrixAddition();
    case 2: return workflow.runMatrixSubtraction();
    case 3: return workflow.runMatrixMultiplication();
    case 4: return workflow.runScalarDivision();
    case 5: return workflow.runTranspose();
    case 6: return workflow.runDeterminant();
    case 7: return workflow.runGaussianWithPivoting();
    case 8: return workflow.runGaussianWithoutPivoting();
    case 9: return workflow.runDoolittle();
    case 10: return workflow.runCrout();
    case 11: return workflow.runCholesky();
    case 12: return workflow.runProperties();
    case 13: return workflow.runGaussJacobi();
    case 14: return workflow.runGaussSeidel();
    case 15: return workflow.runEigenvalue();
    case 16: return workflow.runLagrange();
    case 17: return workflow.runLeastSquare();
    case 18: return workflow.runLeastSquareParabola();
    default: return 0;
    }
}

bool matrixMenu(MatrixUserWorkflow &workflow)
{
    while (true)
    {
        std::cout << "\n--- Matrix Operations ---\n"
                  << "1. Matrix Addition\n"
                  << "2. Matrix Subtraction\n"
                  << "3. Matrix Multiplication\n"
                  << "4. Scalar Division\n"
                  << "5. Transpose\n"
                  << "6. Determinant\n"
                  << "7. Gaussian Elimination with Pivoting\n"
                  << "8. Gaussian Elimination without Pivoting\n"
                  << "9. LU Decomposition (Doolittle)\n"
                  << "10. LU Decomposition (Crout)\n"
                  << "11. Cholesky Decomposition\n"
                  << "12. Matrix Properties & Transforms\n"
                  << "13. Gauss-Jacobi\n"
                  << "14. Gauss-Seidel\n"
                  << "15. Gerschgorin Circle Theorem\n"
                  << "16. Lagrange Interpolation\n"
                  << "17. Least Squares\n"
                  << "18. Least Squares Parabola + Graph\n"
                  << "0. Back\n";
        const int choice = readChoice("Enter your choice: ", 0, 18);
        if (choice == EndOfInput)
            return false;
        if (choice == 0)
            return true;

        try
        {
            const int result = runMatrixOperation(workflow, choice);
            if (result != 0)
                std::cout << "Matrix operation returned status " << result << ".\n";
        }
        catch (const std::exception &error)
        {
            std::cout << "Matrix operation error: " << error.what() << '\n';
        }
        recoverInputAfterOperation();
    }
}

bool rootFindingMenu()
{
    while (true)
    {
        std::cout << "\n--- Root Finding Methods ---\n"
                  << "1. Bisection Method\n"
                  << "2. Newton-Raphson Method\n"
                  << "3. Fixed Point Iteration\n"
                  << "0. Back\n";
        const int choice = readChoice("Enter your choice: ", 0, 3);
        if (choice == EndOfInput)
            return false;
        if (choice == 0)
            return true;

        std::unique_ptr<RootFinder> solver;
        switch (choice)
        {
        case 1: solver = std::make_unique<Bisection>(); break;
        case 2: solver = std::make_unique<NewtonRaphson>(); break;
        case 3: solver = std::make_unique<FixedPoint>(); break;
        default: break;
        }

        try
        {
            const double root = solver->solve();
            std::cout << "\nApproximate Root = " << root << '\n';
        }
        catch (const std::exception &error)
        {
            std::cout << "Root-finding error: " << error.what() << '\n';
        }
    }
}

template <typename InterpolationMethod>
bool runInterpolation(GraphHelper &graphHelper)
{
    std::size_t pointCount = 0;
    if (!readPointCount(pointCount))
        return false;

    std::vector<double> xValues;
    std::vector<double> yValues;
    xValues.reserve(pointCount);
    yValues.reserve(pointCount);
    for (std::size_t index = 0; index < pointCount; ++index)
    {
        double x = 0.0;
        double y = 0.0;
        if (!readFiniteNumber("Enter x" + std::to_string(index) + ": ", x) ||
            !readFiniteNumber("Enter f(x" + std::to_string(index) + "): ", y))
            return false;
        xValues.push_back(x);
        yValues.push_back(y);
    }

    InterpolationMethod interpolation(xValues, yValues);
    std::vector<double> queryValues;
    while (true)
    {
        bool moreQueries = false;
        if (!readYesNo("Do you want to find f(x) for another x value? (y/n): ", moreQueries))
            return false;
        if (!moreQueries)
            break;

        double query = 0.0;
        if (!readFiniteNumber("Enter x value to find f(x): ", query))
            return false;
        queryValues.push_back(query);
    }

    const InterpolationResult result = interpolation.buildResult(queryValues);
    interpolation.writeResultsToFile(result);
    std::cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
    try
    {
        graphHelper.generateInterpolationGraph(result);
        std::cout << "[OUTPUT] Graph -> " << result.graphFile << '\n';
    }
    catch (const std::exception &error)
    {
        std::cout << "Graph generation warning: " << error.what() << '\n';
    }
    return true;
}

bool interpolationMenu(GraphHelper &graphHelper)
{
    while (true)
    {
        std::cout << "\n--- Interpolation Methods ---\n"
                  << "1. Lagrange Interpolation\n"
                  << "2. Newton Interpolation\n"
                  << "0. Back\n";
        const int choice = readChoice("Enter your choice: ", 0, 2);
        if (choice == EndOfInput)
            return false;
        if (choice == 0)
            return true;

        try
        {
            const bool completed = choice == 1
                ? runInterpolation<LagrangeInterpolation>(graphHelper)
                : runInterpolation<NewtonInterpolation>(graphHelper);
            if (!completed)
                return false;
        }
        catch (const std::exception &error)
        {
            std::cout << "Interpolation error: " << error.what() << '\n';
            recoverInputAfterOperation();
        }
    }
}

void generateGraphsSafely(const GraphHelper &graphHelper, const MethodResult &result)
{
    try
    {
        graphHelper.generateGraphs(result);
    }
    catch (const std::exception &error)
    {
        std::cout << "Graph generation warning: " << error.what() << '\n';
    }
}

bool differentiationMenu(RichardsonExtrapolation &differentiation,
                         const GraphHelper &graphHelper)
{
    while (true)
    {
        std::cout << "\n--- Numerical Differentiation ---\n"
                  << "1. Forward Difference\n"
                  << "2. Backward Difference\n"
                  << "3. Central Difference\n"
                  << "4. Richardson Extrapolation\n"
                  << "0. Back\n";
        const int choice = readChoice("Enter your choice: ", 0, 4);
        if (choice == EndOfInput)
            return false;
        if (choice == 0)
            return true;

        try
        {
            MethodResult result;
            switch (choice)
            {
            case 1: result = differentiation.processForwardDifference(); break;
            case 2: result = differentiation.processBackwardDifference(); break;
            case 3: result = differentiation.processCentralDifference(); break;
            case 4: result = differentiation.processRichardsonExtrapolation(); break;
            default: continue;
            }
            differentiation.writeResultsToFile(result);
            std::cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
            generateGraphsSafely(graphHelper, result);
        }
        catch (const std::exception &error)
        {
            std::cout << "Differentiation error: " << error.what() << '\n';
        }
    }
}

bool integrationMenu(TrapezoidalRule &trapezoidalRule,
                     Simpsons13Rule &simpsons13Rule,
                     Simpsons38Rule &simpsons38Rule,
                     const GraphHelper &graphHelper)
{
    while (true)
    {
        std::cout << "\n--- Numerical Integration ---\n"
                  << "1. Trapezoidal Rule\n"
                  << "2. Simpson's 1/3 Rule\n"
                  << "3. Simpson's 3/8 Rule\n"
                  << "0. Back\n";
        const int choice = readChoice("Enter your choice: ", 0, 3);
        if (choice == EndOfInput)
            return false;
        if (choice == 0)
            return true;

        try
        {
            switch (choice)
            {
            case 1:
            {
                const TrapezoidalResult result = trapezoidalRule.processTrapezoidalRule();
                trapezoidalRule.writeResultsToFile(result);
                std::cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
                try
                {
                    graphHelper.generateTrapezoidalGraph(result);
                    std::cout << "[OUTPUT] Graph -> " << result.graphFile << '\n';
                }
                catch (const std::exception &error)
                {
                    std::cout << "Graph generation warning: " << error.what() << '\n';
                }
                break;
            }
            case 2:
            {
                const Simpsons13Result result = simpsons13Rule.processSimpsons13Rule();
                simpsons13Rule.writeResultsToFile(result);
                std::cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
                try
                {
                    graphHelper.generateSimpsons13Graph(result);
                    graphHelper.generateSimpsons13ErrorGraph(result);
                    std::cout << "[OUTPUT] Graphs -> " << result.graphFile
                              << " and " << result.errorGraphFile << '\n';
                }
                catch (const std::exception &error)
                {
                    std::cout << "Graph generation warning: " << error.what() << '\n';
                }
                break;
            }
            case 3:
            {
                const Simpsons38Result result = simpsons38Rule.processSimpsons38Rule();
                simpsons38Rule.writeResultsToFile(result);
                std::cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
                try
                {
                    graphHelper.generateSimpsons38Graph(result);
                    graphHelper.generateSimpsons38ErrorGraph(result);
                    std::cout << "[OUTPUT] Graphs -> " << result.graphFile
                              << " and " << result.errorGraphFile << '\n';
                }
                catch (const std::exception &error)
                {
                    std::cout << "Graph generation warning: " << error.what() << '\n';
                }
                break;
            }
            default:
                break;
            }
        }
        catch (const std::exception &error)
        {
            std::cout << "Integration error: " << error.what() << '\n';
        }
    }
}

bool eigenvalueMenu(const GraphHelper &graphHelper)
{
    while (true)
    {
        std::cout << "\n--- Eigenvalue Methods ---\n"
                  << "1. Power Method\n"
                  << "2. Jacobi Method\n"
                  << "0. Back\n";
        const int choice = readChoice("Enter your choice: ", 0, 2);
        if (choice == EndOfInput)
            return false;
        if (choice == 0)
            return true;

        std::string matrixFilename;
        if (!readToken("Enter matrix filename relative to Input/ (for example matrix_3x3.txt): ",
                       matrixFilename))
            return false;

        try
        {
            if (choice == 1)
            {
                PowerMethod method;
                const PowerMethodResult result = method.process(matrixFilename);
                method.writeResultsToFile(result);
                std::cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
                try
                {
                    graphHelper.generatePowerMethodGraph(result);
                    std::cout << "[OUTPUT] Graph -> " << result.graphFile << '\n';
                }
                catch (const std::exception &error)
                {
                    std::cout << "Graph generation warning: " << error.what() << '\n';
                }
                std::cout << "[SUMMARY] " << result.status << '\n';
            }
            else
            {
                JacobiMethod method;
                const JacobiMethodResult result = method.process(matrixFilename);
                method.writeResultsToFile(result);
                std::cout << "[OUTPUT] Results -> " << result.outputFile << '\n';
                try
                {
                    graphHelper.generateJacobiMethodGraph(result);
                    std::cout << "[OUTPUT] Graph -> " << result.graphFile << '\n';
                }
                catch (const std::exception &error)
                {
                    std::cout << "Graph generation warning: " << error.what() << '\n';
                }
                std::cout << "[SUMMARY] " << result.status << '\n';
            }
        }
        catch (const std::exception &error)
        {
            std::cout << "Eigenvalue method error: " << error.what() << '\n';
        }
    }
}

bool givensRotationMenu()
{
    std::string inputFile;
    if (!readToken("Enter matrix file path (for example Input/matrix_3x3.txt): ", inputFile))
        return false;

    constexpr const char *outputFile = "Output/givens_rotation.txt";
    try
    {
        GivensRotation method;
        const GivensRotationResult result = method.process(inputFile, outputFile);
        method.writeResultsToFile(result);
        std::cout << "Givens Rotation completed for a " << result.matrixDimension
                  << " x " << result.matrixDimension << " matrix.\n"
                  << "Rotations performed: " << result.rotations.size() << '\n'
                  << "[OUTPUT] Results -> " << result.outputFile << '\n';
    }
    catch (const std::exception &error)
    {
        std::cout << "Givens Rotation error: " << error.what() << '\n';
    }
    return true;
}
}

int main()
{
    MatrixUserWorkflow matrixWorkflow;
    RichardsonExtrapolation differentiation;
    TrapezoidalRule trapezoidalRule;
    Simpsons13Rule simpsons13Rule;
    Simpsons38Rule simpsons38Rule;
    GraphHelper graphHelper;

    while (true)
    {
        std::cout << "\n=================================================\n"
                  << "       ISSC_NC NUMERICAL COMPUTING LIBRARY\n"
                  << "=================================================\n\n"
                  << "1. Complex Number Operations\n"
                  << "2. Matrix Operations\n"
                  << "3. Root Finding Methods\n"
                  << "4. Numerical Differentiation\n"
                  << "5. Interpolation Methods\n"
                  << "6. Numerical Integration\n"
                  << "7. Eigenvalue Methods\n"
                  << "8. Givens Rotation\n"
                  << "9. Exit\n";
        const int choice = readChoice("Enter your choice: ", 1, 9);
        if (choice == EndOfInput || choice == 9)
        {
            std::cout << "Exiting ISSC_NC.\n";
            return 0;
        }

        bool continueApplication = true;
        try
        {
            switch (choice)
            {
            case 1: continueApplication = complexMenu(); break;
            case 2: continueApplication = matrixMenu(matrixWorkflow); break;
            case 3: continueApplication = rootFindingMenu(); break;
            case 4: continueApplication = differentiationMenu(differentiation, graphHelper); break;
            case 5: continueApplication = interpolationMenu(graphHelper); break;
            case 6:
                continueApplication = integrationMenu(
                    trapezoidalRule, simpsons13Rule, simpsons38Rule, graphHelper);
                break;
            case 7: continueApplication = eigenvalueMenu(graphHelper); break;
            case 8: continueApplication = givensRotationMenu(); break;
            default: break;
            }
        }
        catch (const std::exception &error)
        {
            std::cout << "Operation error: " << error.what() << '\n';
            recoverInputAfterOperation();
        }

        if (!continueApplication)
        {
            std::cout << "Input ended. Exiting ISSC_NC.\n";
            return 0;
        }
        recoverInputAfterOperation();
    }
}
