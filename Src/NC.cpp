#include "../Include/NC.hpp"

Complex NC::makeComplex(float real, float imaginary) const
{
    return Complex(real, imaginary);
}

Matrix &NC::matrix()
{
    return matrix_;
}

BasicOperation &NC::basicOperations()
{
    return basicOperations_;
}

GaussianElimination &NC::gaussianElimination()
{
    return gaussianElimination_;
}

LUDecomposition &NC::luDecomposition()
{
    return luDecomposition_;
}

IterativeMethod &NC::iterativeMethods()
{
    return iterativeMethods_;
}

EigenValue &NC::eigenvalueBounds()
{
    return eigenvalueBounds_;
}

Lagrange &NC::matrixLagrangeInterpolation()
{
    return matrixLagrangeInterpolation_;
}

LeastSquare &NC::leastSquares()
{
    return leastSquares_;
}

LeastSquareParabola &NC::leastSquaresParabola()
{
    return leastSquaresParabola_;
}

Bisection &NC::bisection()
{
    return bisection_;
}

NewtonRaphson &NC::newtonRaphson()
{
    return newtonRaphson_;
}

FixedPoint &NC::fixedPoint()
{
    return fixedPoint_;
}

MatrixUserWorkflow &NC::matrixWorkflow()
{
    return matrixWorkflow_;
}

NumericalDifferentiation &NC::differentiation()
{
    return differentiation_;
}

RichardsonExtrapolation &NC::richardsonExtrapolation()
{
    return richardsonExtrapolation_;
}

TrapezoidalRule &NC::trapezoidalRule()
{
    return trapezoidalRule_;
}

Simpsons13Rule &NC::simpsons13Rule()
{
    return simpsons13Rule_;
}

Simpsons38Rule &NC::simpsons38Rule()
{
    return simpsons38Rule_;
}

PowerMethod &NC::powerMethod()
{
    return powerMethod_;
}

JacobiMethod &NC::jacobiEigenvalueMethod()
{
    return jacobiEigenvalueMethod_;
}

GivensRotation &NC::givensRotation()
{
    return givensRotation_;
}

GraphHelper &NC::graphHelper()
{
    return graphHelper_;
}

LagrangeInterpolation NC::makeLagrangeInterpolation(
    const vector<double> &xValues, const vector<double> &yValues) const
{
    return LagrangeInterpolation(xValues, yValues);
}

NewtonInterpolation NC::makeNewtonInterpolation(
    const vector<double> &xValues, const vector<double> &yValues) const
{
    return NewtonInterpolation(xValues, yValues);
}