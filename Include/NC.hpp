#ifndef NC_HPP
#define NC_HPP

#include "../Complex/Complex.hpp"
#include "../Matrix/Include/BasicOperation.hpp"
#include "../Matrix/Include/Eigenvalue.hpp"
#include "../Matrix/Include/GaussianElimination.hpp"
#include "../Matrix/Include/Iterativemethod.hpp"
#include "../Matrix/Include/Lagrange.hpp"
#include "../Matrix/Include/LeastSquare.hpp"
#include "../Matrix/Include/LeastSquareParabola.hpp"
#include "../Matrix/Include/LUDecomposition.hpp"
#include "../Matrix/Include/Matrix.hpp"
#include "../Matrix/Include/MatrixUserWorkflow.hpp"
#include "../Numerical_Differentiation/Include/GivensRotation.hpp"
#include "../Numerical_Differentiation/Include/GraphHelper.hpp"
#include "../Numerical_Differentiation/Include/JacobiMethod.hpp"
#include "../Numerical_Differentiation/Include/LagrangeInterpolation.hpp"
#include "../Numerical_Differentiation/Include/NewtonInterpolation.hpp"
#include "../Numerical_Differentiation/Include/NumericalDifferentiation.hpp"
#include "../Numerical_Differentiation/Include/PowerMethod.hpp"
#include "../Numerical_Differentiation/Include/RichardsonExtrapolation.hpp"
#include "../Numerical_Differentiation/Include/Simpsons13Rule.hpp"
#include "../Numerical_Differentiation/Include/Simpsons38Rule.hpp"
#include "../Numerical_Differentiation/Include/TrapezoidalRule.hpp"
#include "../RootFinding/Include/Root.hpp"

#include <vector>

class NC
{
public:
    Complex makeComplex(float real, float imaginary) const;

    Matrix &matrix();
    BasicOperation &basicOperations();
    GaussianElimination &gaussianElimination();
    LUDecomposition &luDecomposition();
    IterativeMethod &iterativeMethods();
    EigenValue &eigenvalueBounds();
    Lagrange &matrixLagrangeInterpolation();
    LeastSquare &leastSquares();
    LeastSquareParabola &leastSquaresParabola();

    Bisection &bisection();
    NewtonRaphson &newtonRaphson();
    FixedPoint &fixedPoint();
    MatrixUserWorkflow &matrixWorkflow();
    NumericalDifferentiation &differentiation();
    RichardsonExtrapolation &richardsonExtrapolation();
    TrapezoidalRule &trapezoidalRule();
    Simpsons13Rule &simpsons13Rule();
    Simpsons38Rule &simpsons38Rule();
    PowerMethod &powerMethod();
    JacobiMethod &jacobiEigenvalueMethod();
    GivensRotation &givensRotation();
    GraphHelper &graphHelper();
    LagrangeInterpolation makeLagrangeInterpolation(const std::vector<double> &xValues,
                                                    const std::vector<double> &yValues) const;
    NewtonInterpolation makeNewtonInterpolation(const std::vector<double> &xValues,
                                                const std::vector<double> &yValues) const;

private:
    Matrix matrix_;
    BasicOperation basicOperations_;
    GaussianElimination gaussianElimination_;
    LUDecomposition luDecomposition_;
    IterativeMethod iterativeMethods_;
    EigenValue eigenvalueBounds_;
    Lagrange matrixLagrangeInterpolation_;
    LeastSquare leastSquares_;
    LeastSquareParabola leastSquaresParabola_;
    Bisection bisection_;
    NewtonRaphson newtonRaphson_;
    FixedPoint fixedPoint_;
    MatrixUserWorkflow matrixWorkflow_;
    NumericalDifferentiation differentiation_;
    RichardsonExtrapolation richardsonExtrapolation_;
    TrapezoidalRule trapezoidalRule_;
    Simpsons13Rule simpsons13Rule_;
    Simpsons38Rule simpsons38Rule_;
    PowerMethod powerMethod_;
    JacobiMethod jacobiEigenvalueMethod_;
    GivensRotation givensRotation_;
    GraphHelper graphHelper_;
};

#endif