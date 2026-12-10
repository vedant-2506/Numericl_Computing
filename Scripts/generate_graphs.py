import csv
from pathlib import Path

import matplotlib

matplotlib.use("Agg")

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.patches import Circle


ROOT = Path(__file__).resolve().parents[1]
DATA = ROOT / "Output" / "Graph_Data"
GRAPH = ROOT / "Graph"


def rows(filename):
    with (DATA / filename).open(newline="", encoding="utf-8") as source:
        return list(csv.DictReader(source))


def numeric_column(data, name):
    return np.asarray([float(row[name]) for row in data], dtype=float)


def save_figure(figure, relative_path):
    output = GRAPH / relative_path
    output.parent.mkdir(parents=True, exist_ok=True)
    if not figure.get_constrained_layout():
        figure.tight_layout()
    figure.savefig(output, dpi=180, bbox_inches="tight")
    plt.close(figure)
    print(output.relative_to(ROOT))


def plot_root_finding():
    curve = rows("root_function.csv")
    roots = rows("root_estimates.csv")
    x = numeric_column(curve, "x")
    y = numeric_column(curve, "f")

    figure, axis = plt.subplots(figsize=(8, 5))
    axis.plot(x, y, color="#176b87", linewidth=2, label="f(x) = 4x^3 - 3x")
    axis.axhline(0.0, color="#333333", linewidth=1)
    markers = {"Bisection": "o", "Newton-Raphson": "s", "Fixed Point": "^"}
    for root in roots:
        root_x = float(root["root"])
        axis.scatter(root_x, 0.0, marker=markers[root["method"]], s=55,
                     label=f"{root['method']}: {root_x:.6f}")
    axis.set(title="Root Estimates for 4x^3 - 3x", xlabel="x", ylabel="f(x)")
    axis.grid(True, alpha=0.25)
    axis.legend()
    save_figure(figure, Path("Root_Finding") / "root_estimates.png")

    figure, axis = plt.subplots(figsize=(8, 5))
    for stem, method in (("bisection", "Bisection"),
                         ("newton_raphson", "Newton-Raphson"),
                         ("fixed_point", "Fixed Point")):
        history = rows(f"{stem}_convergence.csv")
        axis.semilogy(numeric_column(history, "iteration"),
                      numeric_column(history, "absolute_error"), "o-", label=method)
    axis.set(title="Root-Finding Convergence for 4x^3 - 3x",
             xlabel="Iteration", ylabel="Absolute error from analytical root")
    axis.grid(True, which="both", alpha=0.25)
    axis.legend()
    save_figure(figure, Path("Root_Finding") / "root_convergence.png")


def plot_interpolation_and_fitting():
    curves = rows("interpolation_curves.csv")
    points = rows("interpolation_points.csv")
    x = numeric_column(curves, "x")
    figure, axis = plt.subplots(figsize=(8, 5))
    axis.plot(x, numeric_column(curves, "lagrange"), label="Lagrange", linewidth=2)
    axis.plot(x, numeric_column(curves, "newton"), linestyle="--", label="Newton", linewidth=2)
    axis.scatter(numeric_column(points, "x"), numeric_column(points, "y"),
                 color="#b33b2e", zorder=3, label="Data points")
    axis.set(title="Lagrange and Newton Interpolation", xlabel="x", ylabel="y")
    axis.grid(True, alpha=0.25)
    axis.legend()
    save_figure(figure, Path("Interpolation") / "interpolation_comparison.png")

    fit_curves = rows("least_squares_curves.csv")
    fit_points = rows("least_squares_points.csv")
    x_fit = numeric_column(fit_curves, "x")
    figure, axis = plt.subplots(figsize=(8, 5))
    axis.scatter(numeric_column(fit_points, "x"), numeric_column(fit_points, "y"),
                 color="#b33b2e", zorder=3, label="Observed data")
    axis.plot(x_fit, numeric_column(fit_curves, "least_squares"),
              label="Least-squares line", linewidth=2)
    axis.set(title="Least-Squares Linear Fit", xlabel="x", ylabel="y")
    axis.grid(True, alpha=0.25)
    axis.legend()
    save_figure(figure, Path("Interpolation") / "least_squares_fit.png")

    figure, axis = plt.subplots(figsize=(8, 5))
    axis.scatter(numeric_column(fit_points, "x"), numeric_column(fit_points, "y"),
                 color="#b33b2e", zorder=3, label="Observed data")
    axis.plot(x_fit, numeric_column(fit_curves, "parabola"),
              label="Least-squares parabola", linewidth=2)
    axis.set(title="Least-Squares Parabola", xlabel="x", ylabel="y")
    axis.grid(True, alpha=0.25)
    axis.legend()
    save_figure(figure, Path("Interpolation") / "least_squares_parabola.png")


def plot_differentiation():
    comparison = rows("difference_comparison.csv")
    h = numeric_column(comparison, "h")
    figure, axis = plt.subplots(figsize=(8, 5))
    axis.plot(h, numeric_column(comparison, "forward"), "o-", label="Forward")
    axis.plot(h, numeric_column(comparison, "backward"), "s-", label="Backward")
    axis.plot(h, numeric_column(comparison, "central"), "^-", label="Central")
    axis.plot(h, numeric_column(comparison, "exact"), "k--", label="Exact derivative")
    axis.set_xscale("log")
    axis.set(title="Differentiation Schemes for exp(x) at x=1",
             xlabel="Step size h", ylabel="Derivative estimate")
    axis.grid(True, which="both", alpha=0.25)
    axis.legend()
    save_figure(figure, Path("Numerical_Differentiation") / "difference_comparison.png")

    error_data = rows("richardson_error.csv")
    figure, axis = plt.subplots(figsize=(8, 5))
    axis.loglog(numeric_column(error_data, "h"),
                numeric_column(error_data, "absolute_error"), "o-",
                color="#b33b2e", label="Richardson absolute error")
    axis.set(title="Richardson Extrapolation Accuracy for exp(x) at x=1",
             xlabel="Step size h", ylabel="Absolute error")
    axis.grid(True, which="both", alpha=0.25)
    axis.legend()
    save_figure(figure, Path("Numerical_Differentiation") / "richardson_error.png")


def draw_integration(method, title, group_size, polynomial_degree):
    sample_data = rows(f"{method}_samples.csv")
    summary = next(item for item in rows("integration_summary.csv")
                   if item["method"] == method)
    x_nodes = numeric_column(sample_data, "x")
    y_nodes = numeric_column(sample_data, "f")
    x_curve = np.linspace(0.0, 1.0, 500)
    y_curve = x_curve * x_curve

    figure, axis = plt.subplots(figsize=(8, 5))
    axis.plot(x_curve, y_curve, color="#176b87", linewidth=2, label="f(x) = x^2")
    if group_size == 1:
        axis.plot(x_nodes, y_nodes, "o--", color="#b33b2e", label="Trapezoid segments")
        axis.fill_between(x_nodes, y_nodes, 0.0, color="#e9a23b", alpha=0.28,
                          label="Trapezoidal area")
    else:
        for start in range(0, len(x_nodes) - 1, group_size):
            segment_x = x_nodes[start:start + group_size + 1]
            segment_y = y_nodes[start:start + group_size + 1]
            if len(segment_x) != group_size + 1:
                continue
            coefficients = np.polyfit(segment_x, segment_y, polynomial_degree)
            dense_x = np.linspace(segment_x[0], segment_x[-1], 40)
            dense_y = np.polyval(coefficients, dense_x)
            axis.plot(dense_x, dense_y, color="#b33b2e", linewidth=1.5)
            axis.fill_between(dense_x, dense_y, 0.0, color="#e9a23b", alpha=0.24)
        axis.scatter(x_nodes, y_nodes, color="#b33b2e", s=20, label="Quadrature nodes")
        axis.plot([], [], color="#b33b2e", label="Local polynomial approximation")
        axis.fill_between([], [], [], color="#e9a23b", alpha=0.24, label="Approximation area")

    axis.set(title=f"{title}: integral = {float(summary['integral']):.10f}",
             xlabel="x", ylabel="f(x)", xlim=(0.0, 1.0))
    axis.grid(True, alpha=0.25)
    axis.legend()
    save_figure(figure, Path("Numerical_Integration") / f"{method}.png")


def plot_integration():
    draw_integration("trapezoidal", "Trapezoidal Rule", 1, 1)
    draw_integration("simpson_13", "Simpson's 1/3 Rule", 2, 2)
    draw_integration("simpson_38", "Simpson's 3/8 Rule", 3, 3)


def plot_eigenvalue_methods():
    power = rows("power_convergence.csv")
    figure, axis = plt.subplots(figsize=(8, 5))
    axis.plot(numeric_column(power, "iteration"), numeric_column(power, "eigenvalue"), "o-",
              label="Power Method estimate")
    axis.set(title="Power Method Dominant Eigenvalue Convergence",
             xlabel="Iteration", ylabel="Eigenvalue estimate")
    axis.grid(True, alpha=0.25)
    axis.legend()
    save_figure(figure, Path("Eigenvalue_Methods") / "power_method_convergence.png")

    jacobi = rows("jacobi_convergence.csv")
    figure, axis = plt.subplots(figsize=(8, 5))
    for column in jacobi[0]:
        if column == "iteration":
            continue
        axis.plot(numeric_column(jacobi, "iteration"), numeric_column(jacobi, column),
                  marker="o", label=column.replace("_", " "))
    axis.set(title="Jacobi Eigenvalue Estimates by Rotation",
             xlabel="Rotation", ylabel="Eigenvalue estimate")
    axis.grid(True, alpha=0.25)
    axis.legend()
    save_figure(figure, Path("Eigenvalue_Methods") / "jacobi_eigenvalue_convergence.png")

    discs = rows("gershgorin.csv")
    figure, axis = plt.subplots(figsize=(7, 7))
    for disc in discs:
        center = float(disc["centre"])
        radius = float(disc["radius"])
        axis.add_patch(Circle((center, 0.0), radius, fill=False, linewidth=2,
                              label=f"Disc {disc['row']}"))
        axis.scatter(center, 0.0, s=30, color="#b33b2e")
    axis.axhline(0.0, color="#333333", linewidth=1)
    axis.axvline(0.0, color="#333333", linewidth=1)
    axis.set_aspect("equal", adjustable="datalim")
    axis.set(title="Gershgorin Discs in the Complex Plane",
             xlabel="Real part", ylabel="Imaginary part")
    axis.grid(True, alpha=0.25)
    axis.legend()
    save_figure(figure, Path("Eigenvalue_Methods") / "gershgorin_discs.png")


def plot_givens():
    data = rows("givens_matrices.csv")
    dimension = 1 + max(int(item["row"]) for item in data)
    original = np.zeros((dimension, dimension))
    triangular = np.zeros((dimension, dimension))
    for item in data:
        row = int(item["row"])
        column = int(item["column"])
        original[row, column] = float(item["original"])
        triangular[row, column] = float(item["upper"])

    figure, axes = plt.subplots(1, 2, figsize=(10, 5), constrained_layout=True)
    limit = max(abs(original).max(), abs(triangular).max())
    for axis, matrix, title in zip(axes, (original, triangular),
                                   ("Original A", "Upper-triangular R")):
        image = axis.imshow(matrix, cmap="coolwarm", vmin=-limit, vmax=limit)
        axis.set(title=title, xlabel="Column", ylabel="Row",
                 xticks=range(dimension), yticks=range(dimension))
        for row in range(dimension):
            for column in range(dimension):
                axis.text(column, row, f"{matrix[row, column]:.2f}",
                          ha="center", va="center", fontsize=9)
    eliminated_rows = []
    eliminated_columns = []
    for row in range(dimension):
        for column in range(row):
            if abs(original[row, column]) > 1e-12 and abs(triangular[row, column]) <= 1e-12:
                eliminated_rows.append(row)
                eliminated_columns.append(column)
    axes[1].scatter(eliminated_columns, eliminated_rows, marker="x", s=90,
                    linewidths=2, color="#171717", label="Eliminated entries")
    axes[1].legend(loc="upper right", fontsize=8)
    figure.colorbar(image, ax=axes, location="right", shrink=0.8, pad=0.03,
                    label="Matrix value")
    save_figure(figure, Path("Matrix_Methods") / "givens_rotation.png")


def main():
    GRAPH.mkdir(parents=True, exist_ok=True)
    plot_root_finding()
    plot_interpolation_and_fitting()
    plot_differentiation()
    plot_integration()
    plot_eigenvalue_methods()
    plot_givens()


if __name__ == "__main__":
    main()