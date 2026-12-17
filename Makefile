CXX ?= g++
AR ?= ar
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -I.
PICFLAGS ?= -fPIC
BUILD_DIR := build
OBJECT_DIR := $(BUILD_DIR)/obj

LIBRARY_SOURCES := \
	Complex/Complex.cpp \
	RootFinding/Src/Root.cpp \
	$(wildcard Matrix/Src/*.cpp) \
	$(wildcard Numerical_Differentiation/Src/*.cpp) \
	Src/NC.cpp
LIBRARY_OBJECTS := $(patsubst %.cpp,$(OBJECT_DIR)/%.o,$(LIBRARY_SOURCES))
DEPENDENCY_FILES := $(LIBRARY_OBJECTS:.o=.d)

.PHONY: all static shared app app-shared test test-static test-shared graphs clean

all: static shared app app-shared

static: libNC_lib.a

shared: NC_lib.so

libNC_lib.a: $(LIBRARY_OBJECTS)
	$(AR) rcs $@ $^

NC_lib.so: $(LIBRARY_OBJECTS)
	$(CXX) -shared -o $@ $^

$(OBJECT_DIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(PICFLAGS) -MMD -MP -c $< -o $@

app: main.cpp libNC_lib.a
	$(CXX) $(CXXFLAGS) main.cpp -L. -lNC_lib -o nc

app-shared: main.cpp NC_lib.so
	$(CXX) $(CXXFLAGS) main.cpp -L. -l:NC_lib.so -Wl,-rpath,'$$ORIGIN' -o nc_shared

$(BUILD_DIR)/library-link-smoke-static: Tests/LibraryLinkSmoke.cpp libNC_lib.a Makefile
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< -L. -lNC_lib -o $@

$(BUILD_DIR)/library-link-smoke-shared: Tests/LibraryLinkSmoke.cpp NC_lib.so Makefile
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< -L. -l:NC_lib.so -Wl,-rpath,'$$ORIGIN/..' -o $@

$(BUILD_DIR)/all-methods-static: Tests/AllMethodsTest.cpp libNC_lib.a Makefile
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< -L. -lNC_lib -o $@

$(BUILD_DIR)/all-methods-shared: Tests/AllMethodsTest.cpp NC_lib.so Makefile
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< -L. -l:NC_lib.so -Wl,-rpath,'$$ORIGIN/..' -o $@

$(BUILD_DIR)/export-graph-data: Tests/ExportGraphData.cpp libNC_lib.a Makefile
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< -L. -lNC_lib -o $@

graphs: $(BUILD_DIR)/export-graph-data
	@./$<
	python3 Scripts/generate_graphs.py

test-static: $(BUILD_DIR)/library-link-smoke-static $(BUILD_DIR)/all-methods-static
	@mkdir -p Output/Test_Reports
	@./$(BUILD_DIR)/library-link-smoke-static > Output/Test_Reports/static_link_smoke.txt
	@./$(BUILD_DIR)/all-methods-static Output/Test_Reports/static_library_test.txt
	@tail -n 3 Output/Test_Reports/static_library_test.txt

test-shared: $(BUILD_DIR)/library-link-smoke-shared $(BUILD_DIR)/all-methods-shared
	@mkdir -p Output/Test_Reports
	@./$(BUILD_DIR)/library-link-smoke-shared > Output/Test_Reports/shared_link_smoke.txt
	@./$(BUILD_DIR)/all-methods-shared Output/Test_Reports/shared_library_test.txt Output/Test_Reports/complete_test_report.txt
	@tail -n 3 Output/Test_Reports/shared_library_test.txt

test: test-static
	$(MAKE) test-shared

clean:
	rm -rf $(BUILD_DIR) libNC_lib.a NC_lib.so nc nc_shared

-include $(DEPENDENCY_FILES)