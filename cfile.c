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
    double *matrix = (double *)malloc(Y * sizeof(double));
    int *out = malloc(Y * sizeof(int));

    printf("Enter Vi, Vf, and time for each car:\n");
    for (int i = 0; i < Y; i++)
        scanf("%lf %lf %lf", &matrix[i], &matrix[i + Y], &matrix[i + 2 * Y]);

    compute_acceleration(Y, matrix, out);

    printf("\nAcceleration for each car:\n");
    for (int i = 0; i < Y; i++)
        printf("Car %d: %.2f m/s^2\n", i + 1, (double)out[i]);

    return 0;
}