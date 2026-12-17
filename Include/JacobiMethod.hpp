#ifndef JACOBI_METHOD_HPP
#define JACOBI_METHOD_HPP

#include "NumericalDifferentiation.hpp"

#include <cstddef>
#include <string>
#include <vector>

struct JacobiIteration
{
    std::size_t iteration;
    double maximumOffDiagonal;
    bool hasEigenvalueChange;
    double maximumEigenvalueChange;
    double frobeniusOffDiagonalNorm;
    std::vector<double> eigenvalueEstimates;
};

struct JacobiMethodResult
{
    std::string inputFile;
    std::string methodName;
    std::string outputFile;
    std::string graphFile;
    std::size_t matrixDimension;
    double tolerance;
    std::size_t maxIterations;
    std::vector<JacobiIteration> iterations;
    std::vector<double> eigenvalues;
    std::vector<std::vector<double>> eigenvectors;
    double finalMaximumOffDiagonal;
    double finalMaximumEigenvalueChange;
    double finalFrobeniusOffDiagonalNorm;
    bool converged;
    std::string status;
};

/**
 * @brief Computes all eigenpairs of a real symmetric matrix by Jacobi rotations.
 *
 * Each rotation uses A_new = P^T A P and accumulates V_new = V P, so the
 * columns of V remain associated with the diagonal eigenvalue estimates.
 */
class JacobiMethod : public NumericalDifferentiation
{
public:
    JacobiMethod();

    /**
     * @brief Reads a symmetric matrix from Input/ and computes its eigenpairs.
     * @param matrixFilename Filename relative to the Input directory.
     * @param tolerance Maximum permitted absolute off-diagonal entry.
     * @param maxIterations Maximum number of rotations.
     */
    JacobiMethodResult process(const std::string &matrixFilename,
                               double tolerance = 1e-6,
                               std::size_t maxIterations = 10000) const;

    void writeResultsToFile(const JacobiMethodResult &result) const;

private:
    using Matrix = std::vector<std::vector<double>>;

    Matrix readMatrix(const std::string &matrixFilename) const;
    void validateMatrix(const Matrix &matrix) const;
    std::string outputStem(const std::string &matrixFilename) const;
};

#endif
