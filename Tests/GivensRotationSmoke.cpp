#include "../Numerical_Differentiation/Include/GivensRotation.hpp"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;
namespace fs = std::filesystem;

void verifyGivensCase(const string &inputFile)
{
    GivensRotation givens;
    const fs::path outputFile = fs::temp_directory_path() /
                                ("nc_givens_" + fs::path(inputFile).stem().string() + ".txt");
    const GivensRotationResult result = givens.process(inputFile, outputFile.string());

    for (size_t row = 0; row < result.matrixDimension; ++row)
        for (size_t column = 0; column < row; ++column)
            if (abs(result.upperTriangularMatrix[row][column]) > 1e-12)
                throw runtime_error("Givens result is not upper triangular: " + inputFile);

    for (size_t row = 0; row < result.matrixDimension; ++row)
        for (size_t column = 0; column < result.matrixDimension; ++column)
        {
            double reconstructed = 0.0;
            for (size_t inner = 0; inner < result.matrixDimension; ++inner)
                reconstructed += result.accumulatedRotation[row][inner] *
                                 result.originalMatrix[inner][column];
            if (abs(reconstructed - result.upperTriangularMatrix[row][column]) > 1e-12)
                throw runtime_error("Q^T A does not match R: " + inputFile);
        }

    for (const GivensRotationStep &rotation : result.rotations)
        if (abs(rotation.c * rotation.c + rotation.s * rotation.s - 1.0) > 1e-12)
            throw runtime_error("Givens rotation is not orthogonal: " + inputFile);

    givens.writeResultsToFile(result);
    if (!fs::exists(outputFile))
        throw runtime_error("Givens output file was not created: " + outputFile.string());
    fs::remove(outputFile);
}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        cerr << "Usage: givens_smoke <matrix-file> [matrix-file ...]\n";
        return 2;
    }

    try
    {
        for (int index = 1; index < argc; ++index)
            verifyGivensCase(argv[index]);
    }
    catch (const exception &error)
    {
        cerr << error.what() << '\n';
        return 1;
    }

    cout << "Givens rotation checks passed for " << argc - 1 << " matrices.\n";
    return 0;
}