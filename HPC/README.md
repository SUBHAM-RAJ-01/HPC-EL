# MPI Load Balancing Analysis

A parallel computing project that demonstrates the impact of load imbalance in MPI programs and compares static vs dynamic task mapping strategies.

## Prerequisites

- **MPI Implementation**: OpenMPI or MPICH
- **C++ Compiler**: g++ or clang++
- **Python 3** (for visualization): pandas, matplotlib

## Installation

### Linux/macOS

```bash
# Install OpenMPI
sudo apt-get install openmpi-bin libopenmpi-dev  # Ubuntu/Debian
brew install open-mpi                              # macOS

# Install Python dependencies
pip install pandas matplotlib
```

### Windows

```bash
# Install Microsoft MPI
# Download from: https://docs.microsoft.com/en-us/message-passing-interface/microsoft-mpi

# Install Python dependencies
pip install pandas matplotlib
```

## Building the Project

```bash
cd HPC
make
```

Or compile manually:
```bash
mpic++ -O2 -Wall -o load_balance load_balance.cpp
```

## Running the Program

### Basic execution with 4 processes:
```bash
mpirun -np 4 ./load_balance
```

### Try different process counts:
```bash
mpirun -np 2 ./load_balance
mpirun -np 8 ./load_balance
```

## Generating Visualizations

After running the program, generate plots:
```bash
python plot_results.py
```

This creates `load_balance_comparison.png` showing the performance difference.

## Output Files

- **results.csv**: Raw execution time data for each process
- **load_balance_comparison.png**: Visual comparison of static vs dynamic mapping

## Expected Results

The program will display:
- ASCII bar charts comparing execution times
- Performance metrics (efficiency, load imbalance factor)
- Clear demonstration that dynamic mapping reduces idle time

## Cleaning Up

```bash
make clean
```

## Project Structure

```
HPC/
├── load_balance.cpp       # Main MPI program
├── plot_results.py        # Visualization script
├── Makefile              # Build configuration
├── README.md             # This file
└── Explain.md            # Detailed explanation
```
