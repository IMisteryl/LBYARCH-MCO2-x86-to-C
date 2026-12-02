# LBYARCH MCO2 – Car Acceleration (x86-64 Assembly + C)
 
**Group members**
- Calvara, John Michael J.
- Quijano, Andrei Gabriel A.

A program that computes the acceleration of Y cars from a Y × 3 matrix of double-precision values (Initial Velocity in km/h, Final Velocity in km/h, Time in seconds). The acceleration of each car is returned as an integer in m/s².
 
- **C** collects the input, allocates memory, calls the assembly function, checks correctness, times the function, and prints the output.
- **x86-64 assembly (NASM)** converts the velocities to m/s, calculates the acceleration, and converts the result from double to integer, using scalar SIMD registers (`xmm`) and scalar SIMD floating-point instructions (`movsd`, `subsd`, `divsd`, `cvtsd2si`).
## Files
 
| File | Description |
|---|---|
| `cfile.c` | C driver: input, memory allocation, output, correctness check, timing |
| `acceleration.asm` | x86-64 function `compute_acceleration` |
| `run.bat` | Assembles, compiles, links, and runs the program (Windows) |
 
## How to Run (Windows)
 
Requirements: **NASM** and **GCC (MinGW-64)** added to the system `Path`.
 
```
run.bat
```
 
or manually:
 
```
nasm -f win64 acceleration.asm -o acceleration.obj
gcc cfile.c acceleration.obj -o cfile.exe
cfile.exe
```
 
## Input and Output
 
**Input:** number of cars, then one row per car: `Vi, Vf, time` (commas are optional).
 
```
3
0.0, 62.5, 10.1
60.0, 122.3, 5.5
30.0, 160.7, 7.8
```
 
**Output:** integer acceleration (m/s²) per car.
 
```
Car 1: 2 m/s^2
Car 2: 3 m/s^2
Car 3: 5 m/s^2
```
 
## How It Works
 
The assembly function has this C prototype:
 
```c
extern void compute_acceleration(int Y, const double *matrix, int *out);
```
 
Following the Windows x64 calling convention, the parameters arrive in `RCX` (Y), `RDX` (pointer to the matrix, stored row by row), and `R8` (pointer to the output array). For each car, the function:
 
1. Loads Vi, Vf, and time into `xmm0`, `xmm1`, `xmm2` (`movsd`).
2. Subtracts Vi from Vf (`subsd`).
3. Converts km/h to m/s by dividing by 3.6 (`divsd`).
4. Divides by the time to get the acceleration (`divsd`).
5. Converts the double to an integer with `cvtsd2si`, which **rounds to the nearest integer**. This matches the expected output in the specs (for example, 1.72 → 2 and 4.65 → 5; truncating would give 1 and 4).
6. Stores the integer in the output array, then advances the matrix pointer by 24 bytes (3 doubles) and the output pointer by 4 bytes (1 int).
Only volatile registers (`RAX`, `RCX`, `RDX`, `R8`, `XMM0`–`XMM2`) are used, so no registers need to be saved, and the function does not call any C functions, so no shadow space is needed.
 
## Correctness Check
 
The C code contains a reference implementation of the same formula (`compute_acceleration_c`, using `lrint` for round-to-nearest). After each run, every element of the assembly output is compared with the C result and any mismatches are reported.
 
**Screenshot of the program output with the correctness check:**
 
![Program output and correctness check](Test_case/test.png)
 
*(Sample input: 3 cars. All results match: 2, 3, 5. The benchmark inputs for all four sizes also report PASSED.)*
 
## Performance
 
**Test setup:** the assembly function was timed alone, for Y = 10, 100, 1000, and 10000, using randomly generated inputs (Vi: 0–100 km/h, Vf: 0–250 km/h, time: 1–30 s). Each size was run **30 times** and the average was taken, using the Windows `QueryPerformanceCounter` timer. The C reference function was timed the same way for comparison.
 
> Machine: *(fill in: CPU model, RAM, OS)* · Compiler: GCC (MinGW-64), no optimization flags (`gcc cfile.c acceleration.obj`)
 
| Y (cars) | ASM avg (µs) | C avg (µs) | ASM speedup |
|---:|---:|---:|---:|
| 10 | 0.073 | 0.150 | 2.1× |
| 100 | 0.383 | 0.720 | 1.9× |
| 1000 | 3.517 | 6.513 | 1.9× |
| 10000 | 38.413 | 56.777 | 1.5× |
 
### Analysis
 
The assembly version was faster than the C version at every size, by about 1.5× to 2×.
 
Execution time grows roughly in proportion to Y. Going from Y = 1000 to Y = 10000 (10× more cars) took about 11× longer (3.5 µs to 38.4 µs), because the function does the same fixed work for each car: three loads, three divisions, one subtraction, one conversion, and one store. At Y = 10000, that is about 3.8 ns per car for assembly and 5.7 ns per car for C. The divisions are probably the largest cost, since `divsd` is much slower than the other instructions used.
 
The C version was compiled without optimization flags, so it likely does extra memory loads and stores that the assembly avoids by keeping values in `xmm` registers. This probably accounts for much of the gap, and the difference would be expected to shrink if C were compiled with `-O2`, which can generate similar scalar SSE code.
 
The Y = 10 time is below 0.1 µs, which is close to the resolution of the timer, so it is the least precise measurement. The speedup also drops at Y = 10000, which may be because the larger arrays no longer fit as comfortably in the CPU cache, but this was not measured.
 
