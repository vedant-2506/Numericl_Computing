#include "../Include/NC.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

using Grid = vector<vector<double>>;

template <typename Action>
auto withoutConsole(Action &&action) -> decltype(action())
{
    ostringstream sink;
    streambuf *original = cout.rdbuf(sink.rdbuf());
    try
    {
        if constexpr (is_void_v<decltype(action())>)
        {
            action();
            cout.rdbuf(original);
        }
        else
        {
            auto result = action();
            cout.rdbuf(original);
            return result;
        }
    }
    catch (...)
    {
        cout.rdbuf(original);
        throw;
    }
}

Grid readDimensionedMatrix(const string &path)
{
    ifstream input(path);
    int rows = 0;
    int columns = 0;
    if (!input || !(input >> rows >> columns) || rows <= 0 || columns <= 0)
        throw runtime_error("Invalid matrix fixture: " + path);

    Grid matrix(static_cast<size_t>(rows), vector<double>(static_cast<size_t>(columns)));
    for (vector<double> &row : matrix)
        for (double &value : row)
            if (!(input >> value))
                throw runtime_error("Incomplete matrix fixture: " + path);
    return matrix;
}

vector<double> readSolution(const string &path)
{
    ifstream input(path);
    if (!input)
        throw runtime_error("Missing solution output: " + path);

    vector<double> solution;
    string line;
    while (getline(input, line))
    {
        if (line.empty() || line[0] != 'x')
            continue;
        const size_t equals = line.find(" = ");
        if (equals == string::npos)
            continue;
        istringstream valueStream(line.substr(equals + 3));
        double value = 0.0;
        if (valueStream >> value)
            solution.push_back(value);
    }
    return solution;
}

double matrixDifference(const Matrix &actual, const Grid &expected)
{
    if (actual.getRows() != static_cast<int>(expected.size()) || expected.empty() ||
        actual.getCols() != static_cast<int>(expected.front().size()))
        return numeric_limits<double>::infinity();

    double difference = 0.0;
    for (size_t row = 0; row < expected.size(); ++row)
        for (size_t column = 0; column < expected[row].size(); ++column)
            difference = max(difference, abs(actual.get(static_cast<int>(row),
                                                        static_cast<int>(column)) -
                                             expected[row][column]));
    return difference;
}

double gridDifference(const Grid &actual, const Grid &expected)
{
    if (actual.size() != expected.size() || actual.empty() ||
        actual.front().size() != expected.front().size())
        return numeric_limits<double>::infinity();

    double difference = 0.0;
    for (size_t row = 0; row < expected.size(); ++row)
    {
        if (actual[row].size() != expected[row].size())
            return numeric_limits<double>::infinity();
        for (size_t column = 0; column < expected[row].size(); ++column)
            difference = max(difference, abs(actual[row][column] - expected[row][column]));
    }
    return difference;
}

Grid multiply(const Grid &left, const Grid &right)
{
    Grid product(left.size(), vector<double>(right.front().size(), 0.0));
    for (size_t row = 0; row < left.size(); ++row)
        for (size_t column = 0; column < right.front().size(); ++column)
            for (size_t inner = 0; inner < right.size(); ++inner)
                product[row][column] += left[row][inner] * right[inner][column];
    return product;
}

Grid transpose(const Grid &matrix)
{
    Grid result(matrix.front().size(), vector<double>(matrix.size()));
    for (size_t row = 0; row < matrix.size(); ++row)
        for (size_t column = 0; column < matrix[row].size(); ++column)
            result[column][row] = matrix[row][column];
    return result;
}

double linearResidual(const Grid &matrix, const vector<double> &solution,
                      const vector<double> &rightHandSide)
{
    if (solution.size() != matrix.size() || rightHandSide.size() != matrix.size())
        return numeric_limits<double>::infinity();

    double residual = 0.0;
    for (size_t row = 0; row < matrix.size(); ++row)
    {
        double value = -rightHandSide[row];
        for (size_t column = 0; column < matrix[row].size(); ++column)
            value += matrix[row][column] * solution[column];
        residual = max(residual, abs(value));
    }
    return residual;
}

double givensError(const GivensRotationResult &result)
{
    double error = 0.0;
    for (size_t row = 0; row < result.matrixDimension; ++row)
        for (size_t column = 0; column < row; ++column)
            error = max(error, abs(result.upperTriangularMatrix[row][column]));

    for (size_t row = 0; row < result.matrixDimension; ++row)
        for (size_t column = 0; column < result.matrixDimension; ++column)
        {
            double reconstructed = 0.0;
            for (size_t inner = 0; inner < result.matrixDimension; ++inner)
                reconstructed += result.accumulatedRotation[row][inner] *
                                 result.originalMatrix[inner][column];
            error = max(error, abs(reconstructed -
                                   result.upperTriangularMatrix[row][column]));
        }
    return error;
}

class TestReport
{
public:
    explicit TestReport(const string &path, const string &mirrorPath = "")
    {
        outputs_.emplace_back(path);
        if (!outputs_.back())
            throw runtime_error("Cannot create test report: " + path);
        if (!mirrorPath.empty())
        {
            outputs_.emplace_back(mirrorPath);
            if (!outputs_.back())
                throw runtime_error("Cannot create test report: " + mirrorPath);
        }
        for (ofstream &output : outputs_)
            output << "NC Library Method Test Report\n"
                   << "==============================\n\n";
    }

    void numerical(const string &name, const string &reference,
                   double expected, double tolerance,
                   const function<double()> &actualFunction)
    {
        try
        {
            const double actual = withoutConsole(actualFunction);
            const double error = abs(actual - expected);
            const bool passed = isfinite(actual) && error <= tolerance;
            writeResult(name, reference, actual, error, tolerance, passed);
        }
        catch (const exception &error)
        {
            writeFailure(name, reference, error.what());
        }
    }

    void condition(const string &name, const string &reference,
                   double tolerance, const function<double()> &errorFunction)
    {
        numerical(name, reference, 0.0, tolerance, errorFunction);
    }

    void invalidInput(const string &name, const string &reference,
                      const function<void()> &action)
    {
        try
        {
            withoutConsole(action);
            writeFailure(name, reference, "Expected an input-validation exception.");
        }
        catch (const exception &error)
        {
            ++edgePasses_;
            for (ofstream &output : outputs_)
                output << "PASS " << name << " | " << reference
                       << " | rejected: " << error.what() << '\n';
        }
    }

    int finish()
    {
        for (ofstream &output : outputs_)
            output << "\nMethod totals: " << passes_ << "/31 PASS, " << failures_
               << "/31 FAIL\n"
               << "Edge validation checks: " << edgePasses_ << " PASS, "
               << edgeFailures_ << " FAIL\n";
        return failures_ == 0 && edgeFailures_ == 0 ? 0 : 1;
    }

private:
    vector<ofstream> outputs_;
    size_t passes_ = 0;
    size_t failures_ = 0;
    size_t edgePasses_ = 0;
    size_t edgeFailures_ = 0;

    void writeResult(const string &name, const string &reference,
                     double actual, double error, double tolerance, bool passed)
    {
        if (passed)
            ++passes_;
        else
            ++failures_;
        const string resultLine = string(passed ? "PASS " : "FAIL ") + name +
                                  " | expected: " + reference +
                                  " | actual: " + to_string(actual) +
                                  " | absolute error: " + to_string(error) +
                                  " | tolerance: " + to_string(tolerance) + "\n";
        for (ofstream &output : outputs_)
            output << (passed ? "PASS " : "FAIL ") << name
               << " | expected: " << reference
               << " | actual: " << setprecision(17) << actual
               << " | error: " << error
               << " | tolerance: " << tolerance << '\n';

        const size_t separator = name.find(' ');
        const int methodNumber = stoi(name.substr(0, separator));
        string module;
        if (methodNumber <= 3)
            module = "Root_Finding";
        else if (methodNumber <= 9)
            module = "Matrix";
        else if (methodNumber <= 17)
            module = "Linear_Algebra";
        else if (methodNumber <= 20 || methodNumber == 25)
            module = "Interpolation";
        else if (methodNumber <= 24)
            module = "Numerical_Differentiation";
        else if (methodNumber <= 28)
            module = "Numerical_Integration";
        else if (methodNumber <= 30)
            module = "Eigenvalue_Methods";
        else
            module = "Linear_Algebra";

        string filename;
        for (size_t index = separator + 1; index < name.size(); ++index)
        {
            const unsigned char character = static_cast<unsigned char>(name[index]);
            if (isalnum(character))
                filename.push_back(static_cast<char>(tolower(character)));
            else if (!filename.empty() && filename.back() != '_')
                filename.push_back('_');
        }
        while (!filename.empty() && filename.back() == '_')
            filename.pop_back();

        const fs::path resultPath = fs::path("Output") / module / (filename + "_test.txt");
        fs::create_directories(resultPath.parent_path());
        ofstream methodOutput(resultPath);
        if (!methodOutput)
            throw runtime_error("Cannot create per-method result: " + resultPath.string());
        methodOutput << "Method: " << name << '\n' << resultLine;
    }

    void writeFailure(const string &name, const string &reference, const string &reason)
    {
        ++failures_;
        for (ofstream &output : outputs_)
            output << "FAIL " << name << " | expected: " << reference
               << " | exception: " << reason << '\n';
    }
};

Matrix makeMatrix(const Grid &values)
{
    Matrix matrix(static_cast<int>(values.size()), static_cast<int>(values.front().size()));
    for (size_t row = 0; row < values.size(); ++row)
        for (size_t column = 0; column < values[row].size(); ++column)
            matrix.set(static_cast<int>(row), static_cast<int>(column), values[row][column]);
    return matrix;
}

int main(int argc, char **argv)
{
    if (argc < 2 || argc > 3)
    {
        cerr << "Usage: all_methods_test <report-path> [mirror-report-path]\n";
        return 2;
    }

    try
    {
        fs::create_directories(fs::path(argv[1]).parent_path());
        fs::create_directories("Output/Test_Reports");
        TestReport report(argv[1], argc == 3 ? argv[2] : "");
        NC nc;

        report.numerical("1 Bisection", "negative root -sqrt(3/4)", -sqrt(0.75),
                         2e-4, [&] { return nc.bisection().solve(); });
        report.numerical("2 Newton-Raphson", "positive root sqrt(3/4)", sqrt(0.75),
                         2e-4, [&] { return nc.newtonRaphson().solve(); });
        report.numerical("3 Fixed Point", "positive fixed point sqrt(3/4)", sqrt(0.75),
                         2e-4, [&] { return nc.fixedPoint().solve(); });

        const Grid basicAValues{{1.0, 2.0}, {3.0, 4.0}};
        const Grid basicBValues{{5.0, 6.0}, {7.0, 8.0}};
        BasicOperation basicA(2, 2);
        BasicOperation basicB(2, 2);
        for (size_t row = 0; row < 2; ++row)
            for (size_t column = 0; column < 2; ++column)
            {
                basicA.set(static_cast<int>(row), static_cast<int>(column), basicAValues[row][column]);
                basicB.set(static_cast<int>(row), static_cast<int>(column), basicBValues[row][column]);
            }
        const Grid expectedAdd{{6.0, 8.0}, {10.0, 12.0}};
        const Grid expectedSubtract{{-4.0, -4.0}, {-4.0, -4.0}};
        const Grid expectedMultiply{{19.0, 22.0}, {43.0, 50.0}};
        const Grid expectedDivide{{0.5, 1.0}, {1.5, 2.0}};
        const Grid expectedTranspose{{1.0, 3.0}, {2.0, 4.0}};

        report.condition("4 Matrix Addition", "C=A+B with exact integer fixture", 1e-12,
                         [&] { return matrixDifference(basicA.add(basicB), expectedAdd); });
        report.condition("5 Matrix Subtraction", "C=A-B with exact integer fixture", 1e-12,
                         [&] { return matrixDifference(basicA.subtract(basicB), expectedSubtract); });
        report.condition("6 Matrix Multiplication", "C=AB with exact integer fixture", 1e-12,
                         [&] { return matrixDifference(basicA.multiply(basicB), expectedMultiply); });
        report.condition("7 Scalar Division", "A/2 with exact integer fixture", 1e-12,
                         [&] { return matrixDifference(basicA.scalarDivide(2.0), expectedDivide); });
        report.condition("8 Transpose", "A^T with exact integer fixture", 1e-12,
                         [&] { return matrixDifference(basicA.transpose(), expectedTranspose); });

        BasicOperation determinantMatrix(3, 3);
        const Grid determinantValues{{1.0, 2.0, 3.0}, {0.0, 1.0, 4.0}, {5.0, 6.0, 0.0}};
        for (size_t row = 0; row < 3; ++row)
            for (size_t column = 0; column < 3; ++column)
                determinantMatrix.set(static_cast<int>(row), static_cast<int>(column),
                                      determinantValues[row][column]);
        report.numerical("9 Determinant", "det(A)=1", 1.0, 1e-12,
                         [&] { return determinantMatrix.determinant(); });

        const Grid pivotA{{0.0, 2.0, 1.0}, {1.0, -2.0, -3.0}, {2.0, 3.0, 1.0}};
        const vector<double> pivotB{3.0, 0.0, 7.0};
        Matrix augmentedPivot(3, 4);
        for (size_t row = 0; row < 3; ++row)
        {
            for (size_t column = 0; column < 3; ++column)
                augmentedPivot.set(static_cast<int>(row), static_cast<int>(column), pivotA[row][column]);
            augmentedPivot.set(static_cast<int>(row), 3, pivotB[row]);
        }
        ofstream pivotMatrixOutput("Output/Test_Reports/gaussian_pivot_matrix.txt");
        ofstream pivotSolutionOutput("Output/Test_Reports/gaussian_pivot_solution.txt");
        GaussianElimination gaussian;
        report.condition("10 Gaussian Elimination with Pivoting", "Ax=b residual for x=[1,2,-1]", 1e-9,
                         [&] {
                             gaussian.gaussianWithPivoting(augmentedPivot, pivotMatrixOutput,
                                                           pivotSolutionOutput);
                             pivotMatrixOutput.close();
                             pivotSolutionOutput.close();
                             return linearResidual(pivotA,
                                 readSolution("Output/Test_Reports/gaussian_pivot_solution.txt"), pivotB);
                         });

        const Grid systemA{{4.0, 1.0, 0.0}, {1.0, 5.0, 1.0}, {0.0, 1.0, 3.0}};
        const vector<double> systemB{6.0, 10.0, -1.0};
        Matrix augmentedNoPivot(3, 4);
        for (size_t row = 0; row < 3; ++row)
        {
            for (size_t column = 0; column < 3; ++column)
                augmentedNoPivot.set(static_cast<int>(row), static_cast<int>(column), systemA[row][column]);
            augmentedNoPivot.set(static_cast<int>(row), 3, systemB[row]);
        }
        ofstream noPivotMatrixOutput("Output/Test_Reports/gaussian_no_pivot_matrix.txt");
        ofstream noPivotSolutionOutput("Output/Test_Reports/gaussian_no_pivot_solution.txt");
        report.condition("11 Gaussian Elimination without Pivoting", "Ax=b residual for x=[1,2,-1]", 1e-9,
                         [&] {
                             gaussian.gaussianWithoutPivoting(augmentedNoPivot, noPivotMatrixOutput,
                                                              noPivotSolutionOutput);
                             noPivotMatrixOutput.close();
                             noPivotSolutionOutput.close();
                             return linearResidual(systemA,
                                 readSolution("Output/Test_Reports/gaussian_no_pivot_solution.txt"), systemB);
                         });

        LUDecomposition lu;
        report.condition("12 Doolittle LU", "A=LU and Ax=b residual (serialized factor precision)", 1e-5,
                         [&] {
                             lu.doolittleLU("Input/Linear_Algebra/system_A.txt",
                                            "Input/Linear_Algebra/system_b.txt");
                             const Grid lower = readDimensionedMatrix("Output/doolittle_L.txt");
                             const Grid upper = readDimensionedMatrix("Output/doolittle_U.txt");
                             const Grid solutionGrid = {readSolution("Output/doolittle_vector.txt")};
                             const double factorError = gridDifference(multiply(lower, upper), systemA);
                             const vector<double> solution = solutionGrid.front();
                             return max(factorError, linearResidual(systemA, solution, systemB));
                         });
        report.condition("13 Crout LU", "A=LU and Ax=b residual (serialized factor precision)", 1e-5,
                         [&] {
                             lu.croutLU("Input/Linear_Algebra/system_A.txt",
                                        "Input/Linear_Algebra/system_b.txt");
                             const Grid lower = readDimensionedMatrix("Output/crout_L.txt");
                             const Grid upper = readDimensionedMatrix("Output/crout_U.txt");
                             const vector<double> solution = readSolution("Output/crout_vector.txt");
                             return max(gridDifference(multiply(lower, upper), systemA),
                                        linearResidual(systemA, solution, systemB));
                         });
        report.condition("14 Cholesky", "A=LL^T and Ax=b residual (serialized factor precision)", 1e-5,
                         [&] {
                             lu.choleskyDecomposition("Input/Linear_Algebra/system_A.txt",
                                                      "Input/Linear_Algebra/system_b.txt");
                             const Grid lower = readDimensionedMatrix("Output/cholesky_L.txt");
                             const vector<double> solution = readSolution("Output/cholesky_vector.txt");
                             return max(gridDifference(multiply(lower, transpose(lower)), systemA),
                                        linearResidual(systemA, solution, systemB));
                         });

        IterativeMethod iterative;
        report.condition("15 Gauss-Jacobi", "Ax=b residual for x=[1,2,-1]", 1e-7,
                         [&] {
                             iterative.gaussJacobi("Input/Linear_Algebra/system_A.txt",
                                                   "Input/Linear_Algebra/system_b.txt", 1000, 1e-10);
                             return linearResidual(systemA, readSolution("Output/jacobi_vector.txt"), systemB);
                         });
        report.condition("16 Gauss-Seidel", "Ax=b residual for x=[1,2,-1]", 1e-7,
                         [&] {
                             iterative.gaussSeidel("Input/Linear_Algebra/system_A.txt",
                                                   "Input/Linear_Algebra/system_b.txt", 1000, 1e-10);
                             return linearResidual(systemA, readSolution("Output/seidel_vector.txt"), systemB);
                         });

        report.condition("17 Gershgorin Circle Theorem", "centres [4,3,5], radii [2,2,2]", 0.0,
                         [&] {
                             EigenValue bounds;
                             bounds.gerschgorin("Input/Linear_Algebra/gershgorin_matrix.txt");
                             ifstream output("Output/eigen_gerschgorin.txt");
                             const string contents((istreambuf_iterator<char>(output)),
                                                   istreambuf_iterator<char>());
                             const bool found = contents.find("centre = 4.00000, radius = 2.00000") != string::npos &&
                                                contents.find("centre = 3.00000, radius = 2.00000") != string::npos &&
                                                contents.find("centre = 5.00000, radius = 2.00000") != string::npos;
                             return found ? 0.0 : 1.0;
                         });

        report.numerical("18 Lagrange Interpolation", "P(1.5)=2.25 for y=x^2", 2.25, 1e-12,
                         [&] {
                             ifstream points("Input/Interpolation/points_quadratic.txt");
                             ofstream output("Output/Test_Reports/matrix_lagrange.txt");
                             Lagrange interpolation;
                             interpolation.loadDataPoints(points);
                             return interpolation.interpolate(1.5, output);
                         });

        report.condition("19 Least Squares", "degree-2 coefficients [1,1,1]", 1e-10,
                         [&] {
                             ifstream points("Input/Curve_Fitting/points_quadratic.txt");
                             ofstream output("Output/Test_Reports/least_squares.txt");
                             LeastSquare fit;
                             fit.loadSamplePoints(points);
                             const vector<double> coefficients = fit.fit(2, output);
                             return max({abs(coefficients[0] - 1.0), abs(coefficients[1] - 1.0),
                                         abs(coefficients[2] - 1.0)});
                         });
        report.condition("20 Least Squares Parabola", "degree-2 coefficients [1,1,1]", 1e-10,
                         [&] {
                             ifstream points("Input/Curve_Fitting/points_quadratic.txt");
                             ofstream output("Output/Test_Reports/least_squares_parabola.txt");
                             LeastSquareParabola fit;
                             fit.loadSamplePoints(points);
                             const vector<double> coefficients = fit.fit(2, output);
                             return max({abs(coefficients[0] - 1.0), abs(coefficients[1] - 1.0),
                                         abs(coefficients[2] - 1.0)});
                         });

        const function<double(double)> square = [](double x) { return x * x; };
        report.numerical("21 Forward Difference", "f'(2) approximately 4.001 at h=0.001",
                         4.001, 1e-10,
                         [&] { return nc.differentiation().forwardDifference(square, 2.0, 1e-3); });
        report.numerical("22 Backward Difference", "f'(2) approximately 3.999 at h=0.001",
                         3.999, 1e-10,
                         [&] { return nc.differentiation().backwardDifference(square, 2.0, 1e-3); });
        report.numerical("23 Central Difference", "f'(2)=4 for f=x^2", 4.0, 1e-10,
                         [&] { return nc.differentiation().centralDifference(square, 2.0, 1e-3); });
        report.condition("24 Richardson Extrapolation", "quadratic benchmark derivative equals 4", 1e-10,
                         [&] {
                             const MethodResult result = nc.richardsonExtrapolation()
                                                             .processRichardsonExtrapolation(1.0);
                             for (const FunctionResult &functionResult : result.functionResults)
                                 if (functionResult.spec.name == "x^2 + 2x + 1")
                                     return abs(functionResult.samples.front().numericalDerivative - 4.0);
                             return numeric_limits<double>::infinity();
                         });

        report.numerical("25 Newton Interpolation", "P(1.5)=2.25 for y=x^2", 2.25, 1e-12,
                         [&] { return nc.makeNewtonInterpolation({0.0, 1.0, 2.0},
                                                                 {0.0, 1.0, 4.0}).evaluate(1.5); });
        report.numerical("26 Trapezoidal Rule", "composite n=8 integral of x^2 is 0.3359375",
                         0.3359375, 1e-12,
                         [&] { return nc.trapezoidalRule().integrate(square, 0.0, 1.0, 8); });
        report.numerical("27 Simpson's 1/3 Rule", "integral of x^2 on [0,1] is 1/3", 1.0 / 3.0,
                         1e-12,
                         [&] { return nc.simpsons13Rule().integrate(square, 0.0, 1.0, 2); });
        report.numerical("28 Simpson's 3/8 Rule", "integral of x^2 on [0,1] is 1/3", 1.0 / 3.0,
                         1e-12,
                         [&] { return nc.simpsons38Rule().integrate(square, 0.0, 1.0, 3); });

        report.numerical("29 Power Method", "dominant eigenvalue of diag(4,2,1) is 4", 4.0, 1e-6,
                         [&] {
                             const PowerMethodResult result = nc.powerMethod().process(
                                 "Eigenvalue_Methods/power_method_matrix_3x3.txt", 1e-8, 1000);
                             if (!result.converged)
                                 return numeric_limits<double>::infinity();
                             return result.eigenvalue;
                         });
        report.condition("30 Jacobi Eigenvalue Method", "known symmetric eigenpairs satisfy Av=lambda*v",
                         1e-8,
                         [&] {
                             const JacobiMethodResult result = nc.jacobiEigenvalueMethod().process(
                                 "Eigenvalue_Methods/jacobi_symmetric_matrix_3x3.txt", 1e-10, 1000);
                             if (!result.converged)
                                 return numeric_limits<double>::infinity();
                             const Grid matrix{{4.0, 1.0, 1.0}, {1.0, 3.0, 0.0}, {1.0, 0.0, 2.0}};
                             double residual = 0.0;
                             for (size_t pair = 0; pair < result.eigenvalues.size(); ++pair)
                             {
                                 vector<double> eigenvector = result.eigenvectors[pair];
                                 vector<double> rightHandSide(3);
                                 for (size_t row = 0; row < 3; ++row)
                                     rightHandSide[row] = result.eigenvalues[pair] * eigenvector[row];
                                 residual = max(residual, linearResidual(matrix, eigenvector, rightHandSide));
                             }
                             return residual;
                         });
        report.condition("31 Givens Rotation", "upper triangular R with Q^T A=R", 1e-12,
                         [&] {
                             const GivensRotationResult result = nc.givensRotation().process(
                                 "Input/Linear_Algebra/givens_rotation_3x3.txt",
                                 "Output/Test_Reports/givens_rotation_result.txt");
                             nc.givensRotation().writeResultsToFile(result);
                             return givensError(result);
                         });

        report.invalidInput("Edge: scalar division by zero", "division by zero is rejected",
                            [&] { basicA.scalarDivide(0.0); });
        report.invalidInput("Edge: matrix dimension mismatch", "addition of incompatible shapes is rejected",
                            [&] {
                                BasicOperation incompatible(1, 2);
                                basicA.add(incompatible);
                            });
        report.invalidInput("Edge: Simpson 1/3 odd intervals", "odd interval count is rejected",
                            [&] { nc.simpsons13Rule().integrate(square, 0.0, 1.0, 3); });
        report.invalidInput("Edge: Simpson 3/8 invalid interval count", "non-multiple of three is rejected",
                            [&] { nc.simpsons38Rule().integrate(square, 0.0, 1.0, 2); });
        report.invalidInput("Edge: Givens non-square matrix", "non-square input is rejected",
                            [&] {
                                nc.givensRotation().process(
                                    "Input/Linear_Algebra/givens_invalid_nonsquare.txt",
                                    "Output/Test_Reports/invalid_givens.txt");
                            });

        const int status = report.finish();
        cout << "Wrote test results to " << argv[1] << '\n';
        return status;
    }
    catch (const exception &error)
    {
        cerr << "Test harness failed: " << error.what() << '\n';
        return 2;
    }
}