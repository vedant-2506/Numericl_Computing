#include "../Include/JacobiMethod.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>

using namespace std;
namespace fs = std::filesystem;

namespace
{
fs::path resolveInputPath(const string &matrixFilename)
{
    fs::path relativePath(matrixFilename);
    if (relativePath.is_absolute() || relativePath.has_root_name())
        throw invalid_argument("Provide a matrix path relative to Input/.");
    for (const fs::path &component : relativePath)
        if (component == "..")
            throw invalid_argument("Matrix input path must not escape Input/.");

    if (relativePath.begin() != relativePath.end() && *relativePath.begin() == "Input")
        relativePath = relativePath.lexically_relative("Input");
    return fs::path("Input") / relativePath;
}
}

JacobiMethod::JacobiMethod() : NumericalDifferentiation() {}

JacobiMethod::Matrix JacobiMethod::readMatrix(const string &matrixFilename) const
{
    const fs::path inputPath = resolveInputPath(matrixFilename);
    ifstream input(inputPath);
    if (!input)
        throw runtime_error("Cannot open matrix file: " + inputPath.string());

    Matrix matrix;
    string line;
    while (getline(input, line))
    {
        istringstream rowStream(line);
        vector<double> row;
        double value = 0.0;
        while (rowStream >> value)
        {
            if (!isfinite(value))
                throw invalid_argument("Matrix contains a non-finite value.");
            row.push_back(value);
        }
        if (!rowStream.eof())
            throw invalid_argument("Matrix contains a non-numeric value.");
        if (!row.empty())
            matrix.push_back(row);
    }

    validateMatrix(matrix);
    return matrix;
}

void JacobiMethod::validateMatrix(const Matrix &matrix) const
{
    if (matrix.empty())
        throw invalid_argument("Matrix file is empty.");

    const size_t dimension = matrix.front().size();
    if (dimension == 0)
        throw invalid_argument("Matrix must contain at least one value.");
    if (matrix.size() != dimension)
        throw invalid_argument("Jacobi Method requires a square matrix.");

    constexpr double symmetryTolerance = 1e-12;
    for (const vector<double> &row : matrix)
    {
        if (row.size() != dimension)
            throw invalid_argument("Every matrix row must have the same number of columns.");
        for (double value : row)
            if (!isfinite(value))
                throw invalid_argument("Matrix contains a non-finite value.");
    }
    for (size_t row = 0; row < dimension; ++row)
        for (size_t column = row + 1; column < dimension; ++column)
            if (abs(matrix[row][column] - matrix[column][row]) >
                symmetryTolerance * max({1.0, abs(matrix[row][column]), abs(matrix[column][row])}))
                throw invalid_argument("Jacobi Method requires a symmetric matrix.");
}

string JacobiMethod::outputStem(const string &matrixFilename) const
{
    const fs::path filenamePath(matrixFilename);
    if (filenamePath.is_absolute() || filenamePath.has_root_name())
        throw invalid_argument("Provide a matrix path relative to Input/.");
    for (const fs::path &component : filenamePath)
        if (component == "..")
            throw invalid_argument("Matrix input path must not escape Input/.");
    if (filenamePath.extension() != ".txt")
        throw invalid_argument("Matrix input files must use the .txt extension.");
    const string stem = filenamePath.stem().string();
    if (stem.empty())
        throw invalid_argument("Matrix filename must have a valid .txt stem.");
    return stem;
}

JacobiMethodResult JacobiMethod::process(const string &matrixFilename,
                                         double tolerance,
                                         size_t maxIterations) const
{
    if (!isfinite(tolerance) || tolerance <= 0.0)
        throw invalid_argument("Jacobi Method tolerance must be positive and finite.");
    if (maxIterations == 0)
        throw invalid_argument("Jacobi Method maximum iterations must be greater than zero.");

    const Matrix inputMatrix = readMatrix(matrixFilename);
    const size_t dimension = inputMatrix.size();
    Matrix matrix = inputMatrix;
    Matrix eigenvectors(dimension, vector<double>(dimension, 0.0));
    for (size_t index = 0; index < dimension; ++index)
        eigenvectors[index][index] = 1.0;

    JacobiMethodResult result;
    result.inputFile = matrixFilename;
    result.methodName = "Jacobi Method";
    result.outputFile = "Output/Jacobi_Method_" + outputStem(matrixFilename) + ".txt";
    result.graphFile = "Graphs/Jacobi_Method.png";
    result.matrixDimension = dimension;
    result.tolerance = tolerance;
    result.maxIterations = maxIterations;
    result.finalMaximumOffDiagonal = 0.0;
    result.finalMaximumEigenvalueChange = numeric_limits<double>::quiet_NaN();
    result.finalFrobeniusOffDiagonalNorm = 0.0;
    result.converged = false;

    vector<double> previousEstimates;
    size_t rotations = 0;
    while (true)
    {
        size_t p = 0;
        size_t q = dimension > 1 ? 1 : 0;
        double maximumOffDiagonal = 0.0;
        double squaredOffDiagonalNorm = 0.0;
        for (size_t row = 0; row < dimension; ++row)
        {
            for (size_t column = 0; column < dimension; ++column)
            {
                if (row != column)
                {
                    maximumOffDiagonal = max(maximumOffDiagonal, abs(matrix[row][column]));
                    squaredOffDiagonalNorm += matrix[row][column] * matrix[row][column];
                }
            }
            if (row + 1 < dimension)
                for (size_t column = row + 1; column < dimension; ++column)
                    if (abs(matrix[row][column]) > abs(matrix[p][q]))
                    {
                        p = row;
                        q = column;
                    }
        }

        vector<double> diagonalEstimates(dimension);
        for (size_t index = 0; index < dimension; ++index)
            diagonalEstimates[index] = matrix[index][index];
        vector<double> sortedEstimates = diagonalEstimates;
        sort(sortedEstimates.begin(), sortedEstimates.end());

        JacobiIteration sample;
        sample.iteration = rotations + 1;
        sample.maximumOffDiagonal = maximumOffDiagonal;
        sample.hasEigenvalueChange = !previousEstimates.empty();
        sample.maximumEigenvalueChange = sample.hasEigenvalueChange
                                             ? 0.0
                                             : numeric_limits<double>::quiet_NaN();
        if (sample.hasEigenvalueChange)
            for (size_t index = 0; index < dimension; ++index)
                sample.maximumEigenvalueChange =
                    max(sample.maximumEigenvalueChange,
                        abs(sortedEstimates[index] - previousEstimates[index]));
        sample.frobeniusOffDiagonalNorm = sqrt(squaredOffDiagonalNorm);
        sample.eigenvalueEstimates = sortedEstimates;
        result.iterations.push_back(sample);
        result.finalMaximumOffDiagonal = maximumOffDiagonal;
        result.finalMaximumEigenvalueChange = sample.maximumEigenvalueChange;
        result.finalFrobeniusOffDiagonalNorm = sample.frobeniusOffDiagonalNorm;

        if (maximumOffDiagonal < tolerance)
        {
            result.converged = true;
            result.status = "Converged: maximum off-diagonal element is below tolerance.";
            break;
        }
        if (rotations >= maxIterations)
        {
            result.status = "Did not converge within the maximum rotation count.";
            break;
        }

        const double app = matrix[p][p];
        const double aqq = matrix[q][q];
        const double apq = matrix[p][q];
        const double theta = 0.5 * atan2(2.0 * apq, aqq - app);
        const double cosine = cos(theta);
        const double sine = sin(theta);

        for (size_t index = 0; index < dimension; ++index)
        {
            if (index == p || index == q)
                continue;
            const double aip = matrix[index][p];
            const double aiq = matrix[index][q];
            matrix[index][p] = matrix[p][index] = cosine * aip - sine * aiq;
            matrix[index][q] = matrix[q][index] = sine * aip + cosine * aiq;
        }
        matrix[p][p] = cosine * cosine * app - 2.0 * cosine * sine * apq +
                       sine * sine * aqq;
        matrix[q][q] = sine * sine * app + 2.0 * cosine * sine * apq +
                       cosine * cosine * aqq;
        matrix[p][q] = matrix[q][p] = 0.0;

        for (size_t row = 0; row < dimension; ++row)
        {
            const double vip = eigenvectors[row][p];
            const double viq = eigenvectors[row][q];
            eigenvectors[row][p] = cosine * vip - sine * viq;
            eigenvectors[row][q] = sine * vip + cosine * viq;
        }
        previousEstimates = sortedEstimates;
        ++rotations;
    }

    vector<size_t> order(dimension);
    for (size_t index = 0; index < dimension; ++index)
        order[index] = index;
    sort(order.begin(), order.end(),
         [&matrix](size_t left, size_t right) { return matrix[left][left] < matrix[right][right]; });
    result.eigenvalues.resize(dimension);
    result.eigenvectors.assign(dimension, vector<double>(dimension));
    for (size_t sortedIndex = 0; sortedIndex < dimension; ++sortedIndex)
    {
        const size_t originalIndex = order[sortedIndex];
        result.eigenvalues[sortedIndex] = matrix[originalIndex][originalIndex];
        for (size_t row = 0; row < dimension; ++row)
            result.eigenvectors[sortedIndex][row] = eigenvectors[row][originalIndex];
    }
    return result;
}

void JacobiMethod::writeResultsToFile(const JacobiMethodResult &result) const
{
    if (!ensureDirectory("Output"))
        throw runtime_error("Cannot create output directory.");
    ofstream output(result.outputFile);
    if (!output)
        throw runtime_error("Cannot create output file: " + result.outputFile);

    output << "Jacobi Method Results\n"
           << "Input matrix file: " << result.inputFile << "\n"
           << "Matrix dimensions: " << result.matrixDimension << " x " << result.matrixDimension << "\n"
           << "Tolerance: " << scientific << setprecision(12) << result.tolerance << "\n"
           << "Maximum iteration limit: " << result.maxIterations << "\n"
           << "Stopping condition: maximum absolute off-diagonal element < tolerance\n"
           << "Rotation: A_new = P^T A P; eigenvectors: V_new = V P\n"
           << "Status: " << result.status << "\n\n";

    output << left << setw(12) << "Iteration"
           << setw(30) << "Maximum Off-Diagonal Element"
           << setw(34) << "Maximum Eigenvalue Change"
           << "Frobenius Off-Diagonal Norm\n";
    output << string(110, '-') << '\n';
    output << scientific << setprecision(12);
    for (const JacobiIteration &sample : result.iterations)
    {
        output << left << setw(12) << sample.iteration
               << setw(30) << sample.maximumOffDiagonal;
        if (sample.hasEigenvalueChange)
            output << setw(34) << sample.maximumEigenvalueChange;
        else
            output << setw(34) << "N/A";
        output << sample.frobeniusOffDiagonalNorm << '\n';
    }

    output << "\nEigenvalue estimates by iteration (sorted for reporting):\n";
    output << left << setw(12) << "Iteration";
    for (size_t index = 0; index < result.matrixDimension; ++index)
        output << setw(20) << ("lambda_" + to_string(index + 1));
    output << '\n' << string(12 + 20 * result.matrixDimension, '-') << '\n';
    for (const JacobiIteration &sample : result.iterations)
    {
        output << left << setw(12) << sample.iteration;
        for (double value : sample.eigenvalueEstimates)
            output << setw(20) << value;
        output << '\n';
    }

    output << "\nFinal eigenvalues:\n";
    for (size_t index = 0; index < result.eigenvalues.size(); ++index)
        output << "  lambda_" << index + 1 << " = " << result.eigenvalues[index] << '\n';
    output << "Corresponding normalized eigenvectors (columns):\n";
    for (size_t index = 0; index < result.eigenvectors.size(); ++index)
    {
        output << "  lambda_" << index + 1 << ": [";
        for (size_t component = 0; component < result.eigenvectors[index].size(); ++component)
            output << (component == 0 ? "" : ", ") << result.eigenvectors[index][component];
        output << "]\n";
    }
    output << "Final maximum off-diagonal element: " << result.finalMaximumOffDiagonal << '\n'
           << "Final maximum eigenvalue change: ";
    if (result.iterations.back().hasEigenvalueChange)
        output << result.finalMaximumEigenvalueChange << '\n';
    else
        output << "N/A\n";
    output << "Final Frobenius off-diagonal norm: " << result.finalFrobeniusOffDiagonalNorm << '\n'
           << "Iterations performed: " << result.iterations.size() << '\n';
}
