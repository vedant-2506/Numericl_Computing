# Numerical Computing Library (NC)

A modular C++17 numerical-methods project that consolidates the existing Complex, Matrix, Root Finding, and Numerical Differentiation modules behind a small `NC` composition facade. Existing module APIs and standalone programs remain in their original locations.

## Objectives and Features

- Reuse existing method implementations through a root `NC` facade.
- Build `libNC_lib.a` and `NC_lib.so` from the module sources.
- Provide a single 31-choice command-line menu.
- Preserve the module programs, inputs, and prior outputs.
- Exercise all 31 methods through static and shared linking.
- Save test results under `Output/Test_Reports/` and method summaries under `Output/` subfolders.
- Generate method-relevant PNGs under `Graph/` using Matplotlib, based on values exported by the C++ methods.

## Project Structure

```text
Numericl_Computing/
├── Complex/                         # Complex arithmetic and legacy demo
├── RootFinding/                     # Bisection, Newton-Raphson, fixed point
├── Matrix/                           # Matrix, linear algebra, fitting, legacy UI
├── Numerical_Differentiation/        # Differentiation, interpolation, quadrature, eigen methods
├── Lab-test/                         # Separate weather-data Lagrange application
├── Include/NC.hpp                    # Unified composition facade
├── Src/NC.cpp                        # Facade implementations
├── Input/                            # Staged root-level test fixtures
├── Output/                           # Numerical outputs, graph data, test reports
├── Graph/                            # Root-level Matplotlib PNGs
├── Tests/                            # Focused Givens, eigenvalue, and method tests
├── Scripts/generate_graphs.py        # Graph generation from C++-exported data
├── main.cpp                          # Unified 31-method menu
├── Makefile
├── libNC_lib.a
└── NC_lib.so
```

The legacy module files have not been moved. `Lab-test/` is deliberately separate because it defines a different global `Lagrange` class. Do not link multiple global `Lagrange` implementations into the same program.

## Architecture

`NC` uses composition, not multiple inheritance. It owns the existing Matrix workflow, numerical differentiation and integration services, root solvers, Power Method, Jacobi eigenvalue method, and Givens Rotation object. It returns references to existing Matrix service classes and factory-creates the two Numerical Differentiation interpolation types. Existing class names and algorithms are retained.

```cpp
#include "Include/NC.hpp"

int main()
{
	NC nc;
	const Complex z = nc.makeComplex(3.0f, 4.0f);
	const double derivative = nc.differentiation().centralDifference(
		[](double x) { return x * x; }, 2.0, 1e-5);
	return z.norm() > 0.0 && derivative > 0.0 ? 0 : 1;
}
```

## Numerical Methods

All formulas below describe the implemented method. API and file-input limitations are listed in the final column.

| # | Method and purpose | Formula / algorithm | Inputs, output, and use |
|---|---|---|---|
| 1 | Bisection; bracket a real root | $m_k=(a_k+b_k)/2$; keep the sign-changing half interval | Current function and scan interval are hardcoded in `Root.cpp`; returns a root and prints iterations. Useful when a continuous function has a bracket. |
| 2 | Newton-Raphson; fast root refinement | $x_{k+1}=x_k-f(x_k)/f'(x_k)$ | Function, derivative, and initial guess are hardcoded; returns root and prints iterations. Useful near a simple root. |
| 3 | Fixed Point; solve $x=g(x)$ | $x_{k+1}=g(x_k)$ | Iteration mapping and initial value are hardcoded; returns root and prints iterations. Convergence depends on the mapping near the fixed point. |
| 4 | Matrix addition | $C_{ij}=A_{ij}+B_{ij}$ | Equal-size matrices; writes result. Useful for combining linear transformations. |
| 5 | Matrix subtraction | $C_{ij}=A_{ij}-B_{ij}$ | Equal-size matrices; writes result. Useful for residuals and differences. |
| 6 | Matrix multiplication | $C_{ij}=\sum_k A_{ik}B_{kj}$ | Requires columns of $A$ equal rows of $B$; writes result. Composes transformations and systems. |
| 7 | Scalar division | $C_{ij}=A_{ij}/s$ | Matrix and nonzero scalar; writes result. Scales a matrix. |
| 8 | Transpose | $(A^T)_{ij}=A_{ji}$ | Any matrix; writes transposed matrix. Used in least squares and linear algebra. |
| 9 | Determinant | Cofactor expansion in the current implementation | Square matrix; writes scalar determinant. Indicates singularity for small matrices; recursive expansion is not intended for large dense matrices. |
| 10 | Gaussian elimination with partial pivoting | Select largest $|a_{ik}|$ pivot, eliminate below, back-substitute | Augmented square-system input; writes transformed matrix and solution. Pivoting reduces zero/small-pivot failures. |
| 11 | Gaussian elimination without pivoting | Eliminate below each diagonal pivot, then back-substitute | Augmented square-system input; writes transformed matrix and solution. Requires nonzero pivots. |
| 12 | Doolittle LU | $A=LU$, $L_{ii}=1$ | Coefficient matrix and RHS files; writes $L$, $U$, and solution. Used for repeated solves with the same $A$. |
| 13 | Crout LU | $A=LU$, $U_{ii}=1$ | Coefficient matrix and RHS files; writes $L$, $U$, and solution. |
| 14 | Cholesky | $A=LL^T$ | Symmetric positive-definite coefficient matrix and RHS; writes $L$ and solution. |
| 15 | Gauss-Jacobi; solve $Ax=b$ iteratively | $x_i^{(k+1)}=(b_i-\sum_{j\ne i}a_{ij}x_j^{(k)})/a_{ii}$ | Matrix, RHS, iteration limit, tolerance; writes iteration log and solution. Convergence is favored by diagonal dominance. |
| 16 | Gauss-Seidel; sequential linear-system iteration | $x_i^{(k+1)}=(b_i-\sum_{j<i}a_{ij}x_j^{(k+1)}-\sum_{j>i}a_{ij}x_j^{(k)})/a_{ii}$ | Matrix, RHS, iteration limit, tolerance; writes iteration log and solution. |
| 17 | Gershgorin Circle Theorem; bound eigenvalues | Center $a_{ii}$, radius $R_i=\sum_{j\ne i}|a_{ij}|$ | Square matrix file; writes centers/radii and interval bounds. The root graph shows the discs in the complex plane. |
| 18 | Lagrange interpolation; interpolate supplied nodes | $P(x)=\sum_i y_i\prod_{j\ne i}(x-x_j)/(x_i-x_j)$ | Matrix-module file contains point count then $(x,y)$ pairs; returns query value and detailed basis output. |
| 19 | Least squares; fit polynomial coefficients | $c=\arg\min_c\|Xc-y\|_2^2$; current implementation solves normal equations | Point-count and $(x,y)$ pairs, degree, query; writes coefficients and fit statistics. Normal equations can be ill-conditioned. |
| 20 | Least-squares parabola; quadratic fit | $y=a+bx+cx^2$ | Point data and degree (use degree 2); writes coefficients, residuals, RMSE. |
| 21 | Forward difference; estimate first derivative | $f'(x)\approx(f(x+h)-f(x))/h$ | Built-in benchmark functions and selected evaluation point; reports errors over configured step sizes. First-order truncation. |
| 22 | Backward difference; estimate first derivative | $f'(x)\approx(f(x)-f(x-h))/h$ | Built-in benchmarks and evaluation point; first-order truncation. |
| 23 | Central difference; estimate first derivative | $f'(x)\approx(f(x+h)-f(x-h))/(2h)$ | Built-in benchmarks and evaluation point; second-order truncation. |
| 24 | Richardson extrapolation; cancel leading central-difference error | $R(h)=(4D(h/2)-D(h))/3$ | Built-in benchmarks and evaluation point; writes error tables and accuracy graph. |
| 25 | Newton interpolation; interpolate using divided differences | $P(x)=\sum_k f[x_0,\ldots,x_k]\prod_{j<k}(x-x_j)$ | Interactive point list and queries; writes divided-difference table and graph. |
| 26 | Composite trapezoidal integration | $I\approx h(\frac{f_0+f_n}{2}+\sum_{i=1}^{n-1}f_i)$ | Current benchmark integrands and interval counts; writes estimates and error table. |
| 27 | Composite Simpson 1/3 integration | $I\approx\frac h3(f_0+f_n+4\sum f_{odd}+2\sum f_{even})$ | Requires a positive even interval count; writes estimates, errors, and graph. |
| 28 | Composite Simpson 3/8 integration | $I\approx\frac{3h}{8}(f_0+f_n+3\sum_{3\nmid i}f_i+2\sum_{3\mid i}f_i)$ | Requires a positive interval count divisible by 3; writes estimates, errors, and graph. |
| 29 | Power Method; dominant eigenpair | $y_{k+1}=Ax_k$, $x_{k+1}=y_{k+1}/\|y_{k+1}\|_2$; eigenvalue via Rayleigh quotient | Raw square matrix in `Input/`; writes eigenpair, iteration data, and convergence graph. Current stopping test is eigenvalue change. |
| 30 | Jacobi eigenvalue rotations; diagonalize symmetric matrix | $A_{k+1}=P_k^T A_kP_k$, accumulate $V_{k+1}=V_kP_k$ | Raw symmetric matrix in `Input/`; writes eigenvalues/eigenvectors and convergence graph. This is not Gauss-Jacobi iteration. |
| 31 | Givens Rotation; triangularize a general square matrix | $r=\operatorname{hypot}(a,b)$, $c=a/r$, $s=b/r$, $G=\begin{bmatrix}c&s\\-s&c\end{bmatrix}$; apply rotations to obtain $R=Q^TA$ | Accepts a dimension-header matrix or raw rows; writes rotation parameters, intermediate matrices, $R$, and reconstruction error. |

### Distinguishing the Rotation and Jacobi Methods

- **Gauss-Jacobi** iteratively solves a linear system $Ax=b$ using the previous full iterate.
- **Jacobi Eigenvalue Method** applies plane rotations to a symmetric matrix to obtain eigenvalues and eigenvectors.
- **Givens Rotation** applies two-row orthogonal rotations to eliminate entries below the diagonal of a general square matrix.

## Input Formats

- Matrix operations: `rows columns`, followed by matrix values.
- Linear systems: coefficient file `n n` plus $A$ values; RHS file `n 1` plus $b$ values.
- Matrix Lagrange and Matrix curve fitting: point count followed by one `x y` pair per line.
- Power/Jacobi: raw numeric matrix rows; Power accepts a square matrix, Jacobi additionally requires symmetry.
- Givens: either `n n` followed by $n$ rows, or raw square matrix rows. Paths are relative to the selected input root; the menu asks for the path.
- Root-finding, differentiation, and the integration benchmark routines currently use built-in functions; they do not yet accept arbitrary function-expression files.

## Build and Run

Requirements: g++, C++17, GNU Make, Python 3, NumPy, Matplotlib, and Gnuplot for legacy Matrix plotting side effects.

```bash
make                 # static/shared libraries and both root executables
make static          # libNC_lib.a
make shared          # NC_lib.so
make app              # statically linked root menu: ./nc
make app-shared       # shared-linked root menu: ./nc_shared
make test             # link smoke + all 31 method checks through both libraries
make graphs           # execute C++ data exporter, then Matplotlib PNG generation
```

Static client link:

```bash
g++ -std=c++17 -I. client.cpp -L. -lNC_lib -o client
```

Shared client link:

```bash
g++ -std=c++17 -I. client.cpp -L. -l:NC_lib.so -Wl,-rpath,'$ORIGIN' -o client
```

The root `main.cpp` exposes the menu; the module-specific mains remain available in their original folders. Most legacy Matrix workflows prompt for input file paths. Power/Jacobi and Givens prompt for paths under root `Input/`.

## Outputs and Graphs

- Full per-method static report: `Output/Test_Reports/static_library_test.txt`
- Full per-method shared report: `Output/Test_Reports/shared_library_test.txt`
- Complete report: `Output/Test_Reports/complete_test_report.txt`
- Per-method summaries: `Output/<module>/`
- Legacy algorithm outputs and intermediate files: root `Output/` and original module `Output/` folders
- Exported graph source data: `Output/Graph_Data/`
- PNG graphs: `Graph/Root_Finding/`, `Graph/Interpolation/`, `Graph/Numerical_Differentiation/`, `Graph/Numerical_Integration/`, `Graph/Eigenvalue_Methods/`, and `Graph/Matrix_Methods/`

Current graph generation includes root estimates and convergence, Lagrange/Newton interpolation, least-squares line and parabola, difference-method comparison, Richardson error, all three integration rules, Power and Jacobi convergence, Gershgorin discs, and the original/final Givens matrices.

## Verification Results

Verified in this workspace: both libraries build; static and shared root executables start and exit; static/shared link smoke passes; all 31 method tests pass under each link mode; five invalid-input checks pass; 14 graph PNGs were generated and representative graphs visually checked. The exact numerical values and error thresholds are recorded in the test reports.

## Limitations

- Root-finding formulas, derivative/mapping, and initial guesses remain hardcoded in the existing classes.
- Differentiation and quadrature workflows use built-in benchmark functions rather than arbitrary input-function files.
- Several Matrix routines retain fixed output names and Gnuplot side effects for backward compatibility.
- LU/Cholesky solution files use limited display precision; tests account for serialized precision when checking identities/residuals.
- Power Method stopping currently uses consecutive eigenvalue change and does not require the normalized residual to be below the same tolerance.
- The Lab-test weather example extrapolates outside its 23-point sample range and is ill-conditioned; see its existing output and README before interpreting that result.

## Future Work

Add configurable root function/derivative input, arbitrary function input for differentiation/integration, stronger singular-pivot checks in LU routines, higher-precision machine-readable result APIs, and platform-independent plotting/output configuration.
