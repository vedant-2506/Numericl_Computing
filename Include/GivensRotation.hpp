#ifndef GIVENS_ROTATION_HPP
#define GIVENS_ROTATION_HPP

#include <cstddef>
#include <string>
#include <vector>

struct GivensRotationStep
{
    std::size_t pivotRow;
    std::size_t eliminatedRow;
    std::size_t column;
    double a;
    double b;
    double r;
    double c;
    double s;
    std::vector<std::vector<double>> intermediateMatrix;
};

struct GivensRotationResult
{
    std::string inputFile;
    std::string outputFile;
    std::size_t matrixDimension;
    std::vector<std::vector<double>> originalMatrix;
    std::vector<std::vector<double>> upperTriangularMatrix;
    std::vector<std::vector<double>> accumulatedRotation;
    std::vector<GivensRotationStep> rotations;
};

class GivensRotation
{
public:
    GivensRotationResult process(const std::string &inputFile,
                                 const std::string &outputFile) const;

    void writeResultsToFile(const GivensRotationResult &result) const;

private:
    using Matrix = std::vector<std::vector<double>>;

    Matrix readMatrix(const std::string &inputFile) const;
};

#endif