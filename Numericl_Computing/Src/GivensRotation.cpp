#include "../Include/GivensRotation.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

using namespace std;
namespace fs = std::filesystem;

namespace
{
using Matrix = vector<vector<double>>;

bool isPositiveInteger(double value)
{
    return isfinite(value) && value > 0.0 && floor(value) == value;
}

void writeMatrix(ostream &output, const Matrix &matrix)
{
    output << matrix.size() << " x " << matrix.size() << '\n';
    for (const vector<double> &row : matrix)
    {
        for (size_t column = 0; column < row.size(); ++column)
            output << (column == 0 ? "" : " ") << row[column];
        output << '\n';
    }
}

Matrix identityMatrix(size_t dimension)
{
    Matrix identity(dimension, vector<double>(dimension, 0.0));
    for (size_t index = 0; index < dimension; ++index)
        identity[index][index] = 1.0;
    return identity;
}
}

GivensRotation::Matrix GivensRotation::readMatrix(const string &inputFile) const
{
    ifstream input(inputFile);
    if (!input)
        throw runtime_error("Cannot open Givens Rotation input file: " + inputFile);

    Matrix rows;
    string line;
    size_t lineNumber = 0;
    while (getline(input, line))
    {
        ++lineNumber;
        istringstream rowStream(line);
        vector<double> row;
        double value = 0.0;
        while (rowStream >> value)
        {
            if (!isfinite(value))
                throw invalid_argument("Givens Rotation input contains a non-finite value.");
            row.push_back(value);
        }
        if (!rowStream.eof())
            throw invalid_argument("Invalid numeric value in Givens Rotation input at line " +
                                   to_string(lineNumber) + ".");
        if (!row.empty())
            rows.push_back(std::move(row));
    }

    if (rows.empty())
        throw invalid_argument("Givens Rotation input matrix is empty.");

    // Accept the Matrix module's dimension header as well as raw row-wise matrices.
    if (rows.front().size() == 2 && isPositiveInteger(rows.front()[0]) &&
        isPositiveInteger(rows.front()[1]) &&
        rows.front()[0] == static_cast<double>(rows.size() - 1) &&
        rows.front()[1] == rows.front()[0])
        rows.erase(rows.begin());

    const size_t dimension = rows.size();
    for (const vector<double> &row : rows)
        if (row.size() != dimension)
            throw invalid_argument("Givens Rotation requires a square matrix with equal row lengths.");

    return rows;
}

GivensRotationResult GivensRotation::process(const string &inputFile,
                                            const string &outputFile) const
{
    Matrix matrix = readMatrix(inputFile);
    const size_t dimension = matrix.size();

    GivensRotationResult result;
    result.inputFile = inputFile;
    result.outputFile = outputFile;
    result.matrixDimension = dimension;
    result.originalMatrix = matrix;
    result.accumulatedRotation = identityMatrix(dimension);

    for (size_t column = 0; column + 1 < dimension; ++column)
    {
        for (size_t row = dimension - 1; row > column; --row)
        {
            const double a = matrix[column][column];
            const double b = matrix[row][column];
            if (a == 0.0 && b == 0.0)
                continue;

            const double r = hypot(a, b);
            if (!isfinite(r) || r == 0.0)
                throw runtime_error("Givens Rotation could not form a finite rotation.");

            const double c = a / r;
            const double s = b / r;
            for (size_t index = 0; index < dimension; ++index)
            {
                const double pivotValue = matrix[column][index];
                const double targetValue = matrix[row][index];
                matrix[column][index] = c * pivotValue + s * targetValue;
                matrix[row][index] = -s * pivotValue + c * targetValue;

                const double accumulatedPivot = result.accumulatedRotation[column][index];
                const double accumulatedTarget = result.accumulatedRotation[row][index];
                result.accumulatedRotation[column][index] =
                    c * accumulatedPivot + s * accumulatedTarget;
                result.accumulatedRotation[row][index] =
                    -s * accumulatedPivot + c * accumulatedTarget;
            }
            matrix[row][column] = 0.0;

            result.rotations.push_back({column, row, column, a, b, r, c, s, matrix});
        }
    }

    result.upperTriangularMatrix = std::move(matrix);
    return result;
}

void GivensRotation::writeResultsToFile(const GivensRotationResult &result) const
{
    const fs::path outputPath(result.outputFile);
    if (!outputPath.parent_path().empty())
        fs::create_directories(outputPath.parent_path());

    ofstream output(result.outputFile);
    if (!output)
        throw runtime_error("Cannot create Givens Rotation output file: " + result.outputFile);

    output << setprecision(17)
           << "Givens Rotation Results\n"
           << "Input file: " << result.inputFile << "\n"
           << "Dimension: " << result.matrixDimension << " x " << result.matrixDimension << "\n"
           << "Convention: G = [c s; -s c], r = hypot(a, b), c = a/r, s = b/r\n\n"
           << "Original matrix:\n";
    writeMatrix(output, result.originalMatrix);

    for (size_t index = 0; index < result.rotations.size(); ++index)
    {
        const GivensRotationStep &step = result.rotations[index];
        output << "\nRotation " << index + 1 << ": column " << step.column + 1
               << ", rows " << step.pivotRow + 1 << " and " << step.eliminatedRow + 1 << '\n'
               << "a = " << step.a << ", b = " << step.b << ", r = " << step.r
               << ", c = " << step.c << ", s = " << step.s << '\n'
               << "Intermediate matrix:\n";
        writeMatrix(output, step.intermediateMatrix);
    }

    output << "\nAccumulated rotation product (Q^T):\n";
    writeMatrix(output, result.accumulatedRotation);
    output << "\nFinal upper-triangular matrix R:\n";
    writeMatrix(output, result.upperTriangularMatrix);

    double maximumReconstructionError = 0.0;
    for (size_t row = 0; row < result.matrixDimension; ++row)
        for (size_t column = 0; column < result.matrixDimension; ++column)
        {
            double reconstructed = 0.0;
            for (size_t inner = 0; inner < result.matrixDimension; ++inner)
                reconstructed += result.accumulatedRotation[row][inner] *
                                 result.originalMatrix[inner][column];
            maximumReconstructionError = max(maximumReconstructionError,
                                             abs(reconstructed -
                                                 result.upperTriangularMatrix[row][column]));
        }
    output << "\nMaximum |Q^T A - R| = " << maximumReconstructionError << '\n';
}