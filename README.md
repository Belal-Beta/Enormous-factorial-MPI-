Markdown
# Parallel Factorial Performance: MPI vs. Sequential C

This repository demonstrates the efficiency of high-performance computing by calculating large factorials ($100,000!$) using the **GNU Multiple Precision Arithmetic (GMP)** library. It provides a direct comparison between a single-threaded approach and a parallelized approach using **MPI (Message Passing Interface)**.

## 📊 Performance Comparison
The project compares a sequential implementation against an MPI-based parallel implementation. By distributing the multiplication range across multiple CPU cores, the MPI version achieves significant speedup.

| Method | Approach | Hardware Utilization | Result |
| :--- | :--- | :--- | :--- |
| **Sequential** | Standard `for` loop | 1 CPU Core | [cite_start]Baseline Time  |
| **MPI Parallel** | Domain Decomposition | Multiple Processes | [cite_start]Reduced Execution Time  |

---

## 🛠 Prerequisites

To compile and run these programs on **Rocky Linux**, you must have the GMP and OpenMPI development packages installed:

# Install dependencies
sudo dnf install gmp-devel openmpi-devel

# Load the MPI module (required on Rocky/RHEL)
module load mpi/openmpi-x86_64
🏗 How to Compile
1. Sequential Version (comparison.c)
Compiles the standard C code and links the GMP library for arbitrary-precision math.  

Bash
gcc comparison.c -o sequential_app -lgmp
2. MPI Parallel Version (learning_mpi.c)
Compiles the parallel code using the MPI wrapper and links the GMP library.  

Bash
mpicc learning_mpi.c -o mpi_app -lgmp
🏃 How to Run
Run the Sequential Baseline:
Bash
./sequential_app
Run the MPI Optimized Version:
Execute the program using mpirun. You can specify the number of parallel processes with the -np flag:

Bash
# Run with 4 parallel processes
mpirun -np 4 ./mpi_app
🔍 Implementation Details
Sequential Logic (comparison.c)
Uses mpz_mul_ui to multiply integers from 1 to 100,000 in a linear sequence.  

Measured using standard clock_t to calculate total CPU time.  

MPI Parallel Logic (learning_mpi.c)

Workload Distribution: The range (1 to 100,000) is divided into equal segments based on the number of available processes.  


Synchronization: Uses MPI_Barrier to ensure all processes start the timer simultaneously.  

Communication:

Worker processes calculate their local partial factorial.  

Partial results are converted to strings via mpz_get_str and transmitted to the Master process (Rank 0).  

The Master process collects all strings using MPI_Irecv and performs the final multiplications to produce the total result.
