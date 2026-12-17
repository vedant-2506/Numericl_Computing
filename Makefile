CXX ?= g++
CPPFLAGS ?= -IInclude
CXXFLAGS ?= -std=c++17 -O2
LDFLAGS ?=
LDLIBS ?=

TARGET := ISSC_NC
SOURCES := \
	Src/BasicOperation.cpp \
	Src/Cholesky.cpp \
	Src/Complex.cpp \
	Src/CroutLU.cpp \
	Src/CurveFitting.cpp \
	Src/DoolittleLU.cpp \
	Src/Eigenvalue.cpp \
	Src/GaussianElimination.cpp \
	Src/GivensRotation.cpp \
	Src/GraphHelper.cpp \
	Src/Interpolation.cpp \
	Src/ISSC_NC.cpp \
	Src/Iterativemethod.cpp \
	Src/JacobiMethod.cpp \
	Src/Lagrange.cpp \
	Src/LagrangeInterpolation.cpp \
	Src/LeastSquare.cpp \
	Src/LeastSquareParabola.cpp \
	Src/LinearOperation.cpp \
	Src/Matrix.cpp \
	Src/Matrixops.cpp \
	Src/MatrixUserWorkflow.cpp \
	Src/MatrixUtils.cpp \
	Src/NewtonInterpolation.cpp \
	Src/NumericalDifferentiation.cpp \
	Src/PlotHelper.cpp \
	Src/PowerMethod.cpp \
	Src/RichardsonExtrapolation.cpp \
	Src/Root.cpp \
	Src/Simpsons13Rule.cpp \
	Src/Simpsons38Rule.cpp \
	Src/TrapezoidalRule.cpp
HEADERS := $(wildcard Include/*.hpp)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): main.cpp $(SOURCES) $(HEADERS) Makefile
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS) -o $@ main.cpp $(SOURCES) $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
