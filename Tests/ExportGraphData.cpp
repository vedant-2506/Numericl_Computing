#include "../Include/NC.hpp"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

namespace
{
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

void requireOutput(ofstream &output, const string &path)
{
    if (!output)
        throw runtime_error("Cannot create graph data file: " + path);
}

pair<double, string> captureRootOutput(const function<double()> &solve)
{
    ostringstream captured;
    streambuf *original = cout.rdbuf(captured.rdbuf());
    try
    {
        const double root = solve();
        cout.rdbuf(original);
        return {root, captured.str()};
    }
    catch (...)
    {
        cout.rdbuf(original);
        throw;
    }
}

vector<double> numericTokens(const string &line)
{
    istringstream input(line);
    vector<double> values;
    string token;
    while (input >> token)
    {
        char *end = nullptr;
        const double value = strtod(token.c_str(), &end);
        if (end != token.c_str() && *end == '\0')
            values.push_back(value);
    }
    return values;
}

void writeRootHistory(const fs::path &directory, const string &stem,
                      const string &method, const string &iterationText,
                      double exactRoot, size_t estimateColumn)
{
    const fs::path textPath = fs::path("Output/Root_Finding") / (stem + "_result.txt");
    ofstream text(textPath);
    ofstream history(directory / (stem + "_convergence.csv"));
    requireOutput(text, textPath.string());
    requireOutput(history, (directory / (stem + "_convergence.csv")).string());
    text << "Method: " << method << "\nExpected root: " << setprecision(17)
         << exactRoot << "\nIteration history:\n" << iterationText;
    history << "iteration,estimate,absolute_error\n" << setprecision(17);

    istringstream lines(iterationText);
    string line;
    while (getline(lines, line))
    {
        const vector<double> values = numericTokens(line);
        if (values.size() <= estimateColumn)
            continue;
        const double iteration = values.front();
        if (iteration < 1.0 || floor(iteration) != iteration)
            continue;
        const double estimate = values[estimateColumn];
        history << iteration << ',' << estimate << ',' << abs(estimate - exactRoot) << '\n';
    }
}

FunctionResult findFunction(const MethodResult &result, const string &name)
{
    for (const FunctionResult &functionResult : result.functionResults)
        if (functionResult.spec.name == name)
            return functionResult;
    throw runtime_error("Expected function not found in method result: " + name);
}

void exportRootFinding(NC &nc, const fs::path &directory)
{
    const auto bisection = captureRootOutput([&] { return nc.bisection().solve(); });
    const auto newton = captureRootOutput([&] { return nc.newtonRaphson().solve(); });
    const auto fixedPoint = captureRootOutput([&] { return nc.fixedPoint().solve(); });
    const double positiveRoot = sqrt(0.75);

    ofstream curve(directory / "root_function.csv");
    ofstream roots(directory / "root_estimates.csv");
    requireOutput(curve, (directory / "root_function.csv").string());
    requireOutput(roots, (directory / "root_estimates.csv").string());
    curve << "x,f\n" << setprecision(17);
    for (int index = 0; index <= 600; ++index)
    {
        const double x = -1.5 + 3.0 * index / 600.0;
        curve << x << ',' << nc.bisection().f(x) << '\n';
    }
    roots << "method,root\n"
            << "Bisection," << bisection.first << '\n'
            << "Newton-Raphson," << newton.first << '\n'
            << "Fixed Point," << fixedPoint.first << '\n';

        fs::create_directories("Output/Root_Finding");
        writeRootHistory(directory, "bisection", "Bisection", bisection.second,
                   -positiveRoot, 3);
        writeRootHistory(directory, "newton_raphson", "Newton-Raphson", newton.second,
                   positiveRoot, 2);
        writeRootHistory(directory, "fixed_point", "Fixed Point", fixedPoint.second,
                   positiveRoot, 2);
}

void exportInterpolationAndFitting(NC &nc, const fs::path &directory)
{
    const vector<double> xValues{0.0, 1.0, 2.0};
    const vector<double> yValues{0.0, 1.0, 4.0};
    const LagrangeInterpolation lagrange = nc.makeLagrangeInterpolation(xValues, yValues);
    const NewtonInterpolation newton = nc.makeNewtonInterpolation(xValues, yValues);

    ofstream curves(directory / "interpolation_curves.csv");
    ofstream points(directory / "interpolation_points.csv");
    requireOutput(curves, (directory / "interpolation_curves.csv").string());
    requireOutput(points, (directory / "interpolation_points.csv").string());
    curves << "x,lagrange,newton\n" << setprecision(17);
    for (int index = 0; index <= 400; ++index)
    {
        const double x = -0.25 + 2.5 * index / 400.0;
        curves << x << ',' << lagrange.evaluate(x) << ',' << newton.evaluate(x) << '\n';
    }
    points << "x,y\n";
    for (size_t index = 0; index < xValues.size(); ++index)
        points << xValues[index] << ',' << yValues[index] << '\n';

    ifstream linearPoints("Input/Curve_Fitting/points_quadratic.txt");
    ifstream parabolaPoints("Input/Curve_Fitting/points_quadratic.txt");
    ofstream linearDetails("Output/Graph_Data/least_squares_fit.txt");
    ofstream parabolaDetails("Output/Graph_Data/least_squares_parabola_fit.txt");
    if (!linearPoints || !parabolaPoints)
        throw runtime_error("Cannot open curve-fitting graph data input.");
    requireOutput(linearDetails, "Output/Graph_Data/least_squares_fit.txt");
    requireOutput(parabolaDetails, "Output/Graph_Data/least_squares_parabola_fit.txt");
    LeastSquare &linearFit = nc.leastSquares();
    linearFit.loadSamplePoints(linearPoints);
    const vector<double> linearCoefficients = linearFit.fit(1, linearDetails);
    LeastSquareParabola &parabolaFit = nc.leastSquaresParabola();
    parabolaFit.loadSamplePoints(parabolaPoints);
    const vector<double> parabolaCoefficients = parabolaFit.fit(2, parabolaDetails);

    ofstream fitCurves(directory / "least_squares_curves.csv");
    ofstream fitPoints(directory / "least_squares_points.csv");
    requireOutput(fitCurves, (directory / "least_squares_curves.csv").string());
    requireOutput(fitPoints, (directory / "least_squares_points.csv").string());
    fitCurves << "x,least_squares,parabola\n" << setprecision(17);
    for (int index = 0; index <= 400; ++index)
    {
        const double x = -0.25 + 2.5 * index / 400.0;
        fitCurves << x << ','
              << static_cast<const CurveFitting &>(linearFit).predict(x, linearCoefficients)
                  << ',' << parabolaFit.predict(x, parabolaCoefficients) << '\n';
    }
    fitPoints << "x,y\n";
    for (int row = 0; row < 3; ++row)
        fitPoints << row << ',' << row * row + row + 1 << '\n';
}

void exportDifferentiation(NC &nc, const fs::path &directory)
{
    const MethodResult forward = nc.differentiation().processForwardDifference(1.0);
    const MethodResult backward = nc.differentiation().processBackwardDifference(1.0);
    const MethodResult central = nc.differentiation().processCentralDifference(1.0);
    const MethodResult richardson = nc.richardsonExtrapolation().processRichardsonExtrapolation(1.0);
    const FunctionResult &forwardExp = findFunction(forward, "e^x");
    const FunctionResult &backwardExp = findFunction(backward, "e^x");
    const FunctionResult &centralExp = findFunction(central, "e^x");
    const FunctionResult &richardsonExp = findFunction(richardson, "e^x");

    ofstream comparison(directory / "difference_comparison.csv");
    ofstream extrapolation(directory / "richardson_error.csv");
    requireOutput(comparison, (directory / "difference_comparison.csv").string());
    requireOutput(extrapolation, (directory / "richardson_error.csv").string());
    comparison << "h,forward,backward,central,exact\n" << setprecision(17);
    extrapolation << "h,absolute_error\n" << setprecision(17);
    for (size_t index = 0; index < forwardExp.samples.size(); ++index)
        comparison << forwardExp.samples[index].h << ','
                   << forwardExp.samples[index].numericalDerivative << ','
                   << backwardExp.samples[index].numericalDerivative << ','
                   << centralExp.samples[index].numericalDerivative << ','
                   << forwardExp.exactDerivativeAtPoint << '\n';
    for (const DifferentiationSample &sample : richardsonExp.samples)
        extrapolation << sample.h << ',' << sample.absoluteError << '\n';
}

void exportIntegration(NC &nc, const fs::path &directory)
{
    const TrapezoidalResult trapezoidal = nc.trapezoidalRule().processTrapezoidalRule();
    const Simpsons13Result simpsons13 = nc.simpsons13Rule().processSimpsons13Rule();
    const Simpsons38Result simpsons38 = nc.simpsons38Rule().processSimpsons38Rule();
    const vector<pair<string, const IntegrationFunctionResult *>> methods{
        {"trapezoidal", &trapezoidal.functionResults.front()},
        {"simpson_13", &simpsons13.functionResults.front()},
        {"simpson_38", &simpsons38.functionResults.front()}};

    ofstream summary(directory / "integration_summary.csv");
    requireOutput(summary, (directory / "integration_summary.csv").string());
    summary << "method,n,integral,exact\n" << setprecision(17);
    for (const auto &method : methods)
    {
        const IntegrationSample &sample = method.second->samples.front();
        summary << method.first << ',' << sample.intervals << ','
                << sample.numericalIntegral << ',' << sample.exactIntegral << '\n';

        const string filename = method.first + "_samples.csv";
        ofstream samples(directory / filename);
        requireOutput(samples, (directory / filename).string());
        samples << "x,f\n" << setprecision(17);
        for (int index = 0; index <= sample.intervals; ++index)
        {
            const double x = static_cast<double>(index) / sample.intervals;
            samples << x << ',' << method.second->spec.function(x) << '\n';
        }
    }
}

void exportEigenvaluesAndMatrices(NC &nc, const fs::path &directory)
{
    const PowerMethodResult power = nc.powerMethod().process(
        "Eigenvalue_Methods/power_method_matrix_3x3.txt", 1e-8, 1000);
    const JacobiMethodResult jacobi = nc.jacobiEigenvalueMethod().process(
        "Eigenvalue_Methods/jacobi_symmetric_matrix_3x3.txt", 1e-10, 1000);
    nc.eigenvalueBounds().gerschgorin("Input/Linear_Algebra/gershgorin_matrix.txt");
    const GivensRotationResult givens = nc.givensRotation().process(
        "Input/Linear_Algebra/givens_rotation_3x3.txt",
        "Output/Linear_Algebra/givens_rotation_result.txt");
    nc.givensRotation().writeResultsToFile(givens);

    ofstream powerData(directory / "power_convergence.csv");
    ofstream jacobiData(directory / "jacobi_convergence.csv");
    ofstream gershgorinData(directory / "gershgorin.csv");
    ofstream givensData(directory / "givens_matrices.csv");
    requireOutput(powerData, (directory / "power_convergence.csv").string());
    requireOutput(jacobiData, (directory / "jacobi_convergence.csv").string());
    requireOutput(gershgorinData, (directory / "gershgorin.csv").string());
    requireOutput(givensData, (directory / "givens_matrices.csv").string());

    powerData << "iteration,eigenvalue\n" << setprecision(17);
    for (const PowerIteration &iteration : power.iterations)
        powerData << iteration.iteration << ',' << iteration.eigenvalue << '\n';

    jacobiData << "iteration";
    for (size_t index = 0; index < jacobi.matrixDimension; ++index)
        jacobiData << ",lambda_" << index + 1;
    jacobiData << '\n' << setprecision(17);
    for (const JacobiIteration &iteration : jacobi.iterations)
    {
        jacobiData << iteration.iteration;
        for (double eigenvalue : iteration.eigenvalueEstimates)
            jacobiData << ',' << eigenvalue;
        jacobiData << '\n';
    }

    ifstream gershgorinInput("Output/eigen_gerschgorin_plot.dat");
    if (!gershgorinInput)
        throw runtime_error("Gershgorin method did not create its result data.");
    gershgorinData << "row,centre,radius,lower,upper\n";
    size_t discRow = 0;
    double centre = 0.0;
    double radius = 0.0;
    double lower = 0.0;
    double upper = 0.0;
    while (gershgorinInput >> discRow >> centre >> radius >> lower >> upper)
        gershgorinData << discRow << ',' << centre << ',' << radius << ','
                       << lower << ',' << upper << '\n';

    givensData << "row,column,original,upper\n" << setprecision(17);
    for (size_t row = 0; row < givens.matrixDimension; ++row)
        for (size_t column = 0; column < givens.matrixDimension; ++column)
            givensData << row << ',' << column << ',' << givens.originalMatrix[row][column]
                       << ',' << givens.upperTriangularMatrix[row][column] << '\n';
}
}

int main()
{
    try
    {
        fs::create_directories("Output/Graph_Data");
        fs::create_directories("Output/Linear_Algebra");
        NC nc;
        exportRootFinding(nc, "Output/Graph_Data");
        exportInterpolationAndFitting(nc, "Output/Graph_Data");
        exportDifferentiation(nc, "Output/Graph_Data");
        exportIntegration(nc, "Output/Graph_Data");
        withoutConsole([&] { exportEigenvaluesAndMatrices(nc, "Output/Graph_Data"); });
    }
    catch (const exception &error)
    {
        cerr << "Graph data export failed: " << error.what() << '\n';
        return 1;
    }

    cout << "Exported graph data from executed NC methods to Output/Graph_Data/.\n";
    return 0;
}