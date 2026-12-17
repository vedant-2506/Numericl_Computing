# NC Library Development Report

## Scope and Analysis

The workspace began as separate `Complex`, `RootFinding`, `Matrix`, and `Numerical_Differentiation` modules, plus an independent `Lab-test` weather interpolation application. Existing module files and legacy entry points remain in place. The Matrix module supplies matrix storage/operations, direct and iterative solvers, interpolation, curve fitting, Gershgorin bounds, workflow, and Gnuplot support. Numerical Differentiation supplies finite differences, Richardson extrapolation, interpolation, quadrature, Power Method, and Jacobi eigenvalue rotations.

The project had no root build configuration or unified facade. The only existing Makefile belonged to Lab-test. The existing Jacobi eigenvalue implementation was user work in progress when integration began; its files and menu/graph changes were preserved.

## Implemented Integration

- Added root `Include/NC.hpp` and `Src/NC.cpp`. `NC` composes existing algorithm objects and exposes their APIs without replacing module class hierarchies.
- Added root `main.cpp` with choices for all 31 requested methods. Matrix menu operations use the existing `MatrixUserWorkflow`; other choices call existing method services.
- Added `Numerical_Differentiation/Include/GivensRotation.hpp` and `Src/GivensRotation.cpp`. It validates square finite matrices, supports the Matrix dimension-header format and raw rows, uses `std::hypot`, records every rotation/intermediate matrix, accumulates $Q^T$, and writes $R$ plus the maximum reconstruction error.
- Allowed Power/Jacobi matrix readers to accept paths relative to `Input/`, including categorized paths, while rejecting absolute paths and `..` path escape. Existing top-level filenames remain valid.
- Added test fixtures, a 31-method test runner, a link smoke test, a graph-data exporter, and a Matplotlib graph-generation script.

## Build Results

Built successfully with g++ and C++17:

- `libNC_lib.a`
- `NC_lib.so` with PIC objects
- `nc`, linked against the static library
- `nc_shared`, linked against the shared library with `$ORIGIN` rpath

The unified root menu started and exited successfully in both link modes. Build warnings remain in existing Matrix code: hidden virtual overload, unused parameters/variable, and deprecated implicit copy assignment. No build errors remained.

## Test Results

The executed suites are recorded in `Output/Test_Reports/`:

- Static library: **31/31 methods PASS**, **5/5 edge checks PASS**.
- Shared library: **31/31 methods PASS**, **5/5 edge checks PASS**.
- The complete report mirrors the shared-linked method suite.
- Static/shared facade smoke checks passed for Complex, differentiation, Givens, Power, and Jacobi.
- Separate Givens smoke checks passed for the staged 3×3 zero-leading-pivot case and 4×4 case. The tests confirmed triangularity, orthogonality, and $Q^TA\approx R$ within `1e-12`.
- Eigenvalue path checks passed; the Power Method fixture converged near eigenvalue 4, and Jacobi eigenpair residuals were below `1e-8`.

The LU/Cholesky report checks reconstruct from the routines’ existing text outputs, whose limited formatting precision yields residuals around $4\times10^{-6}$ to $6.3\times10^{-6}$. The suite therefore uses `1e-5` for those serialized results; the algorithms themselves were not changed.

## Graphs and Outputs

The graph exporter calls the C++ methods and writes source data under `Output/Graph_Data/`. Matplotlib generated 14 PNGs under the root `Graph/` categories: root estimates/convergence; interpolation comparison; least-squares line/parabola; differentiation comparison; Richardson error; trapezoid and both Simpson rules; Power and Jacobi convergence; Gershgorin discs; Givens original versus triangular matrices. Representative images were inspected after generation.

Per-method test summaries are saved under module subfolders in `Output/`; existing module output files were not moved or deleted. Givens test results are recorded in the complete method report and `Output/Linear_Algebra/givens_rotation_result.txt`.

## Issues and Remaining Limitations

- Root-finding methods retain hardcoded equation/derivative/mapping and starting values.
- Differentiation/integration high-level workflows retain built-in benchmark functions; arbitrary expression-file input is not implemented.
- Existing Matrix routines retain fixed output filenames and plotting side effects.
- LU and Crout lack robust zero-pivot handling; these known algorithm risks remain unchanged in this phase.
- Power Method convergence checks successive eigenvalue estimates, not the normalized residual threshold.
- The Lab-test saved weather result extrapolates 23 points to hour 26, outside the input range; its output is numerically unstable and should not be treated as a valid temperature estimate.
- Existing Complex division still lacks a zero-denominator guard.

The full 31-method suite passed for both library link modes, but these limitations mean the library is not yet a general arbitrary-function, fully configurable scientific-computing API. No Git commit or push was performed.