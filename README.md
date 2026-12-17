<h1 align="center">ISSC_NC — Numerical Computing Library</h1>

<p align="center">
  A friendly C++ toolbox for solving equations, matrices, derivatives, integrals, and more.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue" alt="C++17">
  <img src="https://img.shields.io/badge/build-make%20%7C%20g%2B%2B-brightgreen" alt="Build">
  <img src="https://img.shields.io/badge/libraries-static%20%2B%20shared-lightgrey" alt="Libraries">
</p>

---

##  What is it?

Many real-world problems have no neat formula. Engineers and scientists use **numerical methods**: step-by-step procedures that get closer and closer to the right answer.

**ISSC_NC** is a collection of these methods, written from scratch in C++17 with no external maths libraries. You can use it in three ways:

1.  **As a program**: pick an option from a menu and type your numbers.
2.  **As a library**: link it into your own C++ project.
3.  **As study material**: every method is a small, readable class.

---

##  Menu at a glance

| # | Menu | Operations |
|:-:|---|:-:|
| 1 | Complex Numbers | 6 |
| 2 | Matrix Operations | 18 |
| 3 | Root Finding | 3 |
| 4 | Numerical Differentiation | 4 |
| 5 | Interpolation | 2 |
| 6 | Numerical Integration | 3 |
| 7 | Eigenvalue Methods | 2 |
| 8 | Givens Rotation | 1 |
| 9 | Exit | |

**39 operations in total.**

---

##  Quick start

Choose the option that fits you.

### Option 1: Run the full project (menu program)

You need **g++** and **make**. On Ubuntu or Debian:

```bash
sudo apt update
sudo apt install -y g++ make gnuplot-nox     # gnuplot is optional (for graphs only)
```

Then get the code and run it:

```bash
git clone https://github.com/vedant-2506/Numericl_Computing.git
cd Numericl_Computing
make run
```

> 💡 Always run the program from the folder that contains `Makefile`. Inputs and outputs use relative folders.

### Option 2: Use only the library (no full project)

Use this if you want to write your own C++ program with the library. You need **g++** (C++17) and a **Linux x86-64** computer (on Windows, use WSL).

**1. Create a folder and download the library files**

Download `libISSC_NC-linux-x86_64.zip` from the [Releases page](https://github.com/vedant-2506/Numericl_Computing/releases). Then unzip it into your folder:

```bash
mkdir my_project && cd my_project
unzip ~/Downloads/libISSC_NC-linux-x86_64.zip
```

Your folder should now contain:

```text
my_project/
├── Include/          # All header files (.hpp)
├── libISSC_NC.a      # Static library
└── libISSC_NC.so     # Shared library
```

**2. Write your program**

Create `client.cpp` in the same folder:

```cpp
#include "Matrix.hpp"
#include <iostream>

int main()
{
    Matrix a(2, 2);
    a(0, 0) = 4; a(0, 1) = 7;
    a(1, 0) = 2; a(1, 1) = 6;

    std::cout << "det(A) = " << a.determinant() << "\n";
    return 0;
}
```

**3. Build and run**

```bash
# Static library (the program runs on its own)
g++ -std=c++17 -IInclude client.cpp -L. -l:libISSC_NC.a -o client

# Or shared library (keep libISSC_NC.so next to the program)
g++ -std=c++17 -IInclude client.cpp -L. -l:libISSC_NC.so -Wl,-rpath,'$ORIGIN' -o client

./client
```

> 💡 Include only the header you need, such as `Matrix.hpp`. Avoid including `Complex.hpp` twice.

---

## 🖥️ The main file (`main.cpp`)

`main.cpp` is the **menu program**. It shows the menu, reads your choice, and calls the right class from the library. It contains **no maths itself**, so the methods stay in `Src/`.

###  Menu tree

```text
Main menu (1–9)
├── 1  Complex Numbers           → 1 Add · 2 Subtract · 3 Multiply · 4 Divide · 5 Conjugate · 6 Norm · 0 Back
├── 2  Matrix Operations         → 1 to 18 (see the Methods section) · 0 Back
├── 3  Root Finding              → 1 Bisection · 2 Newton-Raphson · 3 Fixed Point · 0 Back
├── 4  Numerical Differentiation → 1 Forward · 2 Backward · 3 Central · 4 Richardson · 0 Back
├── 5  Interpolation             → 1 Lagrange · 2 Newton · 0 Back
├── 6  Numerical Integration     → 1 Trapezoidal · 2 Simpson 1/3 · 3 Simpson 3/8 · 0 Back
├── 7  Eigenvalue Methods        → 1 Power method · 2 Jacobi · 0 Back
├── 8  Givens Rotation           → asks for a matrix file directly
└── 9  Exit
```

###  What you see in the terminal

Starting the program shows the main menu:

```text
=================================================
       ISSC_NC NUMERICAL COMPUTING LIBRARY
=================================================

1. Complex Number Operations
2. Matrix Operations
3. Root Finding Methods
4. Numerical Differentiation
5. Interpolation Methods
6. Numerical Integration
7. Eigenvalue Methods
8. Givens Rotation
9. Exit
Enter your choice:
```

**Example: find the determinant of a matrix.** Type `2` (Matrix), then `6` (Determinant), then the file path:

```text
Enter your choice: 2
--- Matrix Operations ---
...
Enter your choice: 6
Enter square matrix file: Input/m1.txt
Determinant = -2
[OUTPUT] Result -> Output/result_determinant.txt
```

Each submenu ends with `0. Back`, which returns to the main menu. Type `9` at the main menu to exit.

###  Output and graphs

| What | Where it is saved | Example |
|---|---|---|
| Text results | `Output/` | `Output/result_determinant.txt` contains `Determinant = -2` |
| Graph images | `Graphs/` | `Graphs/ForwardDifference_Sin.png` |

Some methods print a table in the terminal as well as saving it. Graph images need **gnuplot**. Without it, the calculation still runs, and you only see a warning.

### ➕ Add a new option (copy-paste guide)

To add an option to the **Matrix** menu, make three small changes in `main.cpp`:

```cpp
// 1) Inside matrixMenu(): add a line to the printed menu
<< "19. My New Method\n"

// 2) Inside matrixMenu(): allow the new number
const int choice = readChoice("Enter your choice: ", 0, 19);

// 3) Inside runMatrixOperation(): connect the number to your method
case 19: return workflow.runMyNewMethod();
```

Then add `runMyNewMethod()` to the `MatrixUserWorkflow` class in `Include/MatrixUserWorkflow.hpp` and `Src/MatrixUserWorkflow.cpp`. Finally, run `make clean && make` and test the new option.

---

##  Methods

### 1. Complex Numbers (menu 1)

A complex number is written `a + bi`, where `i² = −1`.

| # | Operation | What it does | How it works | Use it when |
|:-:|---|---|---|---|
| 1 | Addition | Adds real and imaginary parts | $(a+bi)+(c+di)=(a+c)+(b+d)i$ | Combining two values |
| 2 | Subtraction | Subtracts real and imaginary parts | $(a+bi)-(c+di)=(a-c)+(b-d)i$ | Finding a difference |
| 3 | Multiplication | Multiplies two complex numbers | $(ac-bd)+(ad+bc)i$ | Rotating and scaling in the plane |
| 4 | Division | Divides two complex numbers | Multiply top and bottom by the conjugate of the divisor | Dividing signals or phasors |
| 5 | Conjugate | Flips the sign of the imaginary part | $\overline{a+bi}=a-bi$ | Needed for division and size |
| 6 | Norm | Distance from zero | $\sqrt{a^2+b^2}$ | Finding the size of a complex number |

### 2. Matrix Operations (menu 2)

A matrix is a table of numbers.

| # | Operation | What it does | How it works | Use it when |
|:-:|---|---|---|---|
| 1 | Addition | Adds two matrices cell by cell | $C_{ij}=A_{ij}+B_{ij}$ | Combining two tables of the same size |
| 2 | Subtraction | Subtracts two matrices cell by cell | $C_{ij}=A_{ij}-B_{ij}$ | Finding differences or residuals |
| 3 | Multiplication | Combines rows with columns | $C_{ij}=\sum_k A_{ik}B_{kj}$ | Combining transformations |
| 4 | Scalar division | Divides every cell by one number | $C_{ij}=A_{ij}/s$ | Scaling a matrix |
| 5 | Transpose | Swaps rows and columns | $(A^T)_{ij}=A_{ji}$ | Used inside least squares |
| 6 | Determinant | One number that tells if a matrix can be inverted | Cofactor expansion along the first row | Small square matrices |
| 7 | Gaussian elimination (pivoting) | Turns a system into a triangle, then solves from the bottom up, swapping rows for safety | Pick the largest pivot, eliminate below, back-substitute | Solving $A\mathbf{x}=\mathbf{b}$. This is the default choice |
| 8 | Gaussian elimination (no pivoting) | Same as above, without swapping rows | Eliminate below each diagonal element, back-substitute | Comparing with the pivoting version |
| 9 | LU decomposition (Doolittle) | Splits $A$ into a lower and an upper triangle | $A=LU$, with $L_{ii}=1$ | Solving many systems with the same $A$ |
| 10 | LU decomposition (Crout) | Same idea, with $U_{ii}=1$ | $A=LU$, with $U_{ii}=1$ | An alternative to Doolittle |
| 11 | Cholesky | Fast splitting for symmetric positive-definite matrices | $A=LL^T$ | Symmetric positive-definite systems |
| 12 | Matrix properties and inverse | Checks what kind of matrix you have and computes the inverse | Checks square, symmetric, diagonal, and diagonally dominant; inverse by Gauss-Jordan | A quick health check before choosing a solver |
| 13 | Gauss-Jacobi | Improves all unknowns at once, step by step | $x_i^{(k+1)}=\dfrac{b_i-\sum_{j\ne i}a_{ij}x_j^{(k)}}{a_{ii}}$ | Iterative solving of large systems |
| 14 | Gauss-Seidel | Like Gauss-Jacobi, but uses new values as soon as they appear | Same as Jacobi, but uses the newest $x_j$ values | Usually faster than Gauss-Jacobi |
| 15 | Gerschgorin circles | Draws circles that must contain every eigenvalue | Centre $a_{ii}$, radius $R_i=\sum_{j\ne i}\lvert a_{ij}\rvert$ | A quick bound on eigenvalues |
| 16 | Lagrange interpolation | Finds the polynomial that passes through all data points | $P(x)=\sum_i y_i\prod_{j\ne i}\dfrac{x-x_j}{x_i-x_j}$ | Estimating values between known points |
| 17 | Least squares | Finds the polynomial closest on average to noisy points | Solves $X^TXc=X^Ty$ | Fitting a trend to measurements |
| 18 | Least-squares parabola | Least squares with a residual table, error, and a plotted curve | $y=a_0+a_1x+a_2x^2+\dots$ | Fitting a curve and checking the error |

### 3. Root Finding (menu 3)

These methods find $x$ where $f(x)=0$.

| # | Method | What it does | How it works | Use it when |
|:-:|---|---|---|---|
| 1 | Bisection | Cuts an interval in half, keeping the half where the sign changes | $m=(a+b)/2$, then keep the half that still contains a root | Slow but always safe |
| 2 | Newton-Raphson | Follows the tangent line down to the x-axis | $x_{k+1}=x_k-\dfrac{f(x_k)}{f'(x_k)}$ | Very fast when the guess is close |
| 3 | Fixed-point iteration | Rewrites $f(x)=0$ as $x=g(x)$ and keeps applying $g$ | $x_{k+1}=g(x_k)$ | When $g$ is a good rewriting of the equation |

### 4. Numerical Differentiation (menu 4)

These methods estimate the slope $f'(x)$ using only function values.

| # | Method | What it does | How it works | Accuracy |
|:-:|---|---|---|---|
| 1 | Forward difference | Slope from $x$ to $x+h$ | $\dfrac{f(x+h)-f(x)}{h}$ | First order |
| 2 | Backward difference | Slope from $x-h$ to $x$ | $\dfrac{f(x)-f(x-h)}{h}$ | First order |
| 3 | Central difference | Slope using both sides | $\dfrac{f(x+h)-f(x-h)}{2h}$ | Second order |
| 4 | Richardson extrapolation | Combines two central differences to cancel the main error | $R(h)=\dfrac{4D(h/2)-D(h)}{3}$ | Higher accuracy |

### 5. Interpolation (menu 5)

| # | Method | What it does | How it works | Use it when |
|:-:|---|---|---|---|
| 1 | Lagrange interpolation | Builds one polynomial through all points | $P(x)=\sum_i y_i L_i(x)$ | You want the polynomial shown step by step |
| 2 | Newton interpolation | Builds the same polynomial with a divided-difference table | $P(x)=\sum_k f[x_0,\dots,x_k]\prod_{j<k}(x-x_j)$ | You may add new points later |

### 6. Numerical Integration (menu 6)

These methods estimate the area $\int_a^b f(x)\,dx$ by adding up simple shapes.

| # | Method | What it does | How it works | Accuracy | Rule |
|:-:|---|---|---|---|---|
| 1 | Trapezoidal rule | Uses strips with slanted tops | $I\approx h\left[\frac{f_0+f_n}{2}+\sum_{i=1}^{n-1}f_i\right]$ | $O(h^2)$ | Any $n$ |
| 2 | Simpson's 1/3 rule | Fits a parabola over every pair of strips | $I\approx\frac{h}{3}\left[f_0+f_n+4\sum f_{odd}+2\sum f_{even}\right]$ | $O(h^4)$ | $n$ must be even |
| 3 | Simpson's 3/8 rule | Fits a cubic over every three strips | $I\approx\frac{3h}{8}\left[f_0+f_n+3\sum_{3\nmid i}f_i+2\sum_{3\mid i}f_i\right]$ | $O(h^4)$ | $n$ must be divisible by 3 |

### 7. Eigenvalue Methods (menu 7)

Eigenvalues describe the natural scaling directions of a matrix. They appear in vibrations, stability, and principal components.

| # | Method | What it does | How it works | Use it when |
|:-:|---|---|---|---|
| 1 | Power method | Finds the **largest** eigenvalue and its eigenvector | $y_{k+1}=Ax_k$, then normalise | You only need the dominant eigenvalue |
| 2 | Jacobi eigenvalue method | Rotates a **symmetric** matrix until it is diagonal | $A_{k+1}=P_k^TA_kP_k$ | You need all eigenvalues and eigenvectors |

### 8. Givens Rotation (menu 8)

| # | Method | What it does | How it works | Use it when |
|:-:|---|---|---|---|
| 1 | Givens rotation | Makes all entries below the diagonal zero, one at a time, using small rotations | $c=\dfrac{a}{r}$, $s=\dfrac{b}{r}$, $r=\sqrt{a^2+b^2}$ | Building a triangular matrix. It is the basis of QR methods |

---

##  Which "Jacobi" is which?

- **Gauss-Jacobi** (matrix menu, #13) **solves** $A\mathbf{x}=\mathbf{b}$ iteratively.
- **Jacobi eigenvalue method** (menu 7) **finds eigenvalues** of a symmetric matrix.

They have the same name but solve different problems.

---

##  Input files

| Used by | What the file looks like |
|---|---|
| Matrix operations | First line `rows columns`, then the numbers |
| Linear systems | Coefficient file `n n` + the matrix, and a vector file `n 1` + the values |
| Lagrange and least squares | First line the number of points, then one `x y` pair per line |
| Power and Jacobi (menu 7) | Only the numbers, one row per line. Jacobi needs a symmetric matrix |
| Givens rotation (menu 8) | `n n` header and rows, or only the rows |

Interpolation, differentiation, and integration take their input from the menu, or use built-in test functions.

---

##  Use it as a library

| File | Type | How it works |
|---|---|---|
| `libISSC_NC.a` | Static | Copied into your program at build time. The program runs on its own. |
| `libISSC_NC.so` | Shared | Loaded when the program starts. Keep the file next to your program. |

**A small example** (`client.cpp`, placed in the project folder):

```cpp
#include "Matrix.hpp"
#include <iostream>

int main()
{
    Matrix a(2, 2);
    a(0, 0) = 4; a(0, 1) = 7;
    a(1, 0) = 2; a(1, 1) = 6;

    std::cout << "det(A) = " << a.determinant() << "\n";
    return 0;
}
```

**Build it** (run from the project folder):

```bash
# Static library
g++ -std=c++17 -IInclude client.cpp -L. -l:libISSC_NC.a -o client

# Shared library (Linux)
g++ -std=c++17 -IInclude client.cpp -L. -l:libISSC_NC.so -Wl,-rpath,'$ORIGIN' -o client

./client
```

> 💡 Include only the header you need, such as `Matrix.hpp`. Avoid including `Complex.hpp` twice.

<details>
<summary><b>🔧 Rebuild the libraries from source (optional)</b></summary>

Run these from the project folder:

```bash
# Static library
mkdir -p build/static
for f in Src/*.cpp; do
  g++ -std=c++17 -O2 -IInclude -c "$f" -o "build/static/$(basename "${f%.cpp}").o"
done
ar rcs libISSC_NC.a build/static/*.o

# Shared library
mkdir -p build/shared
for f in Src/*.cpp; do
  g++ -std=c++17 -O2 -fPIC -IInclude -c "$f" -o "build/shared/$(basename "${f%.cpp}").o"
done
g++ -shared -o libISSC_NC.so build/shared/*.o
```

</details>

---

##  Project layout

```text
Numericl_Computing/
├── Include/          # Header files (.hpp): what you #include
├── Src/              # Source files (.cpp): how each method works
├── Input/            # Sample input files
├── Output/           # Saved results
├── Graphs/           # Saved graph images
├── main.cpp          # The interactive menu program
├── Makefile          # Build commands
├── libISSC_NC.a      # Static library
└── libISSC_NC.so     # Shared library
```

---

## 👤 Author

**Vedant Divate**: MSc Scientific Computing student, SCMS

🔗 GitHub: [github.com/vedant-2506](https://github.com/vedant-2506)


---

