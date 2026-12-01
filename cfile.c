// Names:
// Calvara, John Michael J.
// Quijano, Andrei Gabriel A.
//
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <windows.h>

extern void compute_acceleration(int Y, const double *matrix, int *out);

int main() {
    double V_final, V_initial, time, acceleration;
    int Y;
    printf("Enter number of cars:");
    scanf("%d", &Y);
    double *matrix = (double *)malloc(Y * 3 * sizeof(double));
    int *out = malloc(Y * sizeof(int));

    printf("Enter Vi, Vf, and time for each car:\n");
    for (int i = 0; i < Y; i++)
        scanf("%lf %lf %lf", &matrix[i*3], &matrix[i*3 + 1], &matrix[i*3 + 2]);

    compute_acceleration(Y, matrix, out);

    printf("\nAcceleration for each car:\n");
    for (int i = 0; i < Y; i++)
        printf("Car %d: %.2f m/s^2\n", i + 1, out[i]);

    return 0;
}