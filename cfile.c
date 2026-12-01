// Names:
// Calvara, John Michael J.
// Quijano, Andrei Gabriel A.
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <windows.h>

#define BENCHMARK_RUNS 30

extern void compute_acceleration(int Y, const double *matrix, int *out);

// Reference C implementation for correctness verification and README comparison
void compute_acceleration_c(int Y, const double *matrix, int *out) {
    for (int i = 0; i < Y; i++) {
        double vi = matrix[i * 3];
        double vf = matrix[i * 3 + 1];
        double t  = matrix[i * 3 + 2];
        double a  = ((vf - vi) / 3.6) / t;
        out[i] = (int)lrint(a); // Matches cvtsd2si round-to-nearest-even
    }
}

// Verifies that every element in the assembly output matches the C reference
int verify_correctness(int Y, const int *out_asm, const int *out_c) {
    int mismatches = 0;
    for (int i = 0; i < Y; i++) {
        if (out_asm[i] != out_c[i]) {
            if (mismatches < 5) {
                printf("  Mismatch at row %d: ASM = %d, Expected (C) = %d\n",
                       i, out_asm[i], out_c[i]);
            }
            mismatches++;
        }
    }
    return mismatches;
}

// Parses one row supporting both "0.0, 62.5, 10.1" and "0.0 62.5 10.1"
int read_car_row(double *vi, double *vf, double *t) {
    char line[256];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == ',') {
                line[i] = ' ';
            }
        }
        if (sscanf(line, "%lf %lf %lf", vi, vf, t) == 3) {
            return 1;
        }
    }
    return 0;
}

void run_benchmarks(void) {
    int sizes[] = {10, 100, 1000, 10000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);
    srand((unsigned int)time(NULL));

    printf("\n==============================================================\n");
    printf("PERFORMANCE BENCHMARK & CORRECTNESS CHECK (%d runs per size)\n", BENCHMARK_RUNS);
    printf("==============================================================\n");
    printf("%-10s | %-16s | %-16s | %-12s\n",
           "Y (Cars)", "ASM Avg (us)", "C Avg (us)", "Correctness");
    printf("--------------------------------------------------------------\n");

    for (int s = 0; s < num_sizes; s++) {
        int Y = sizes[s];
        double *matrix = (double *)malloc((size_t)Y * 3 * sizeof(double));
        int *out_asm   = (int *)malloc((size_t)Y * sizeof(int));
        int *out_c     = (int *)malloc((size_t)Y * sizeof(int));

        if (!matrix || !out_asm || !out_c) {
            printf("Memory allocation failed for Y = %d\n", Y);
            free(matrix);
            free(out_asm);
            free(out_c);
            continue;
        }

        // Initialize random test inputs (T >= 1.0s to prevent division by zero)
        for (int i = 0; i < Y; i++) {
            matrix[i * 3]     = ((double)rand() / RAND_MAX) * 100.0;        // Vi: 0 - 100 km/h
            matrix[i * 3 + 1] = ((double)rand() / RAND_MAX) * 250.0;        // Vf: 0 - 250 km/h
            matrix[i * 3 + 2] = 1.0 + ((double)rand() / RAND_MAX) * 29.0;   // T:  1 - 30 s
        }

        // Time x86-64 Assembly function ONLY (30 runs)
        double total_asm_us = 0.0;
        for (int r = 0; r < BENCHMARK_RUNS; r++) {
            QueryPerformanceCounter(&start);
            compute_acceleration(Y, matrix, out_asm);
            QueryPerformanceCounter(&end);
            total_asm_us += (double)(end.QuadPart - start.QuadPart) * 1e6 / (double)freq.QuadPart;
        }

        // Time C reference function (30 runs) for GitHub README analysis
        double total_c_us = 0.0;
        for (int r = 0; r < BENCHMARK_RUNS; r++) {
            QueryPerformanceCounter(&start);
            compute_acceleration_c(Y, matrix, out_c);
            QueryPerformanceCounter(&end);
            total_c_us += (double)(end.QuadPart - start.QuadPart) * 1e6 / (double)freq.QuadPart;
        }

        int mismatches = verify_correctness(Y, out_asm, out_c);

        printf("%-10d | %-16.3f | %-16.3f | %-12s\n",
               Y,
               total_asm_us / BENCHMARK_RUNS,
               total_c_us / BENCHMARK_RUNS,
               mismatches == 0 ? "PASSED" : "FAILED");

        free(matrix);
        free(out_asm);
        free(out_c);
    }
    printf("==============================================================\n");
}

int main(void) {
    int Y;
    printf("Enter number of cars: ");
    if (scanf("%d", &Y) != 1 || Y <= 0) {
        printf("Invalid number of cars.\n");
        return 1;
    }

    // Clear remaining newline from input buffer before reading rows
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    double *matrix = (double *)malloc((size_t)Y * 3 * sizeof(double));
    int *out_asm   = (int *)malloc((size_t)Y * sizeof(int));
    int *out_c     = (int *)malloc((size_t)Y * sizeof(int));

    if (!matrix || !out_asm || !out_c) {
        printf("Memory allocation failed.\n");
        free(matrix);
        free(out_asm);
        free(out_c);
        return 1;
    }

    printf("Enter Vi, Vf, and time for each car (e.g., 0.0, 62.5, 10.1):\n");
    for (int i = 0; i < Y; i++) {
        if (!read_car_row(&matrix[i * 3], &matrix[i * 3 + 1], &matrix[i * 3 + 2])) {
            printf("Invalid input on row %d.\n", i + 1);
            free(matrix);
            free(out_asm);
            free(out_c);
            return 1;
        }
    }

    compute_acceleration(Y, matrix, out_asm);
    compute_acceleration_c(Y, matrix, out_c);

    printf("\nAcceleration for each car:\n");
    for (int i = 0; i < Y; i++) {
        printf("Car %d: %d m/s^2\n", i + 1, out_asm[i]);
    }

    int mismatches = verify_correctness(Y, out_asm, out_c);
    printf("\nSample Correctness Check: %s (%d mismatches)\n",
           mismatches == 0 ? "PASSED" : "FAILED", mismatches);

    free(matrix);
    free(out_asm);
    free(out_c);

    // Run automated timing & correctness suite for Y = {10, 100, 1000, 10000}
    run_benchmarks();

    return 0;
}