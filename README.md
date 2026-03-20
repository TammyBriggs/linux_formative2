# Linux Programming Formative Assessment

This repository contains the source code for the Linux system programming assessment, covering process management, IPC, I/O performance, and multithreading.

---

## Prerequisites
To compile and run the programs in this repository, you need a Linux environment with the following installed:

- GCC (GNU Compiler Collection)
- `strace` utility
- POSIX Threads library (`pthread`)

---

## Question 1: Process Creation, Pipes, and System Call Tracing

### Compilation and Execution
```bash
# Compile the program
gcc q1.c -o q1

# Run and generate the strace log
strace -f -e trace=process,file,desc -o strace_q1.txt ./q1
```

---

## Question 2: System Calls vs Standard I/O

### Execution and Profiling Instructions

To accurately test the performance, you must first generate a dummy file:

```bash
# 1. Generate a 100MB test file
dd if=/dev/urandom of=large_file.dat bs=1M count=100

# 2. Compile both versions
gcc q2_v1.c -o q2_v1
gcc q2_v2.c -o q2_v2

# 3. Run and Profile with strace
strace -c ./q2_v1 large_file.dat dest_v1.dat
strace -c ./q2_v2 large_file.dat dest_v2.dat
```

---

## Question 3: Multithreaded Prime Counter

### Compilation and Execution
```bash
# Compile with the pthread flag
gcc q3.c -o q3 -pthread

# Execute
./q3
```

---

## Question 4: Concurrent File Processing

### Compilation and Execution
```bash
# Compile the program
gcc q4.c -o search -pthread

# Execution Format:
# ./search <keyword> <output.txt> <file1.txt> <file2.txt> ... <number_of_threads>

# Example Setup & Tests:
echo "Linux is an OS." > f1.txt
echo "No keywords here." > f2.txt
echo "Linux Linux Linux" > f3.txt

./search Linux results.txt f1.txt f2.txt f3.txt 2
./search Linux results.txt f1.txt f2.txt f3.txt 8
./search Linux results.txt f1.txt f2.txt f3.txt 32

# View results
cat results.txt
```
