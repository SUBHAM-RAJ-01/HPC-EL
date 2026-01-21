CXX = mpic++
CXXFLAGS = -O2 -Wall
TARGET = load_balance
SRC = load_balance.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET) results.csv load_balance_comparison.png

run: $(TARGET)
	mpirun -np 4 ./$(TARGET)

.PHONY: all clean run
