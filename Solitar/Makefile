CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wpedantic -Wextra -g
TARGET_DIR = bin
SOLITAIRE_TESTER = $(TARGET_DIR)/solitaire_tester
SOLITAIRE_SOLVER = $(TARGET_DIR)/solitaire_solver

# Default target
all: $(SOLITAIRE_TESTER) $(SOLITAIRE_SOLVER)

# solitaire_tester
$(SOLITAIRE_TESTER): main.cpp board.cpp board.h
	@mkdir -p $(TARGET_DIR)
	$(CXX) $(CXXFLAGS) -o $(SOLITAIRE_TESTER) main.cpp board.cpp

# solitaire_solver
$(SOLITAIRE_SOLVER): solver.cpp board.cpp board.h
	@mkdir -p $(TARGET_DIR)
	$(CXX) $(CXXFLAGS) -o $(SOLITAIRE_SOLVER) solver.cpp board.cpp

# Specific targets
solitaire_tester: $(SOLITAIRE_TESTER)

solitaire_solver: $(SOLITAIRE_SOLVER)

# Clean build files
clean:
	rm -rf $(TARGET_DIR)
	rm -f *.o

.PHONY: all clean solitaire_tester solitaire_solver
