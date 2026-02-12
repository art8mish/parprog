#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "mpi.h"


const double T_MAX = 1.0;
const double X_MAX = 1.0;

const int T_STEPS = 100;
const int X_STEPS = 100;

const int K = T_STEPS;
const int M = X_STEPS;

const double dt = T_MAX / (double)T_STEPS;
const double dx = X_MAX / (double)X_STEPS;

const int MAIN_PROC = 0;

const char *DATA_F_PATH = "./data/u.csv";

double func(double t, double x) {
    return x * cos(t);
}

double phi(double x) {
    return x * x;
}

double psi(double t) {
    return sin(t);
}

double **init_u() {
    double **u = (double**) calloc(T_STEPS, sizeof(double));
    for (int i = 0; i < T_STEPS; i++) {
        u[i] = (double*) calloc(X_STEPS, sizeof(double));
    }

    for (int m = 0; m < X_STEPS; ++m)
        u[0][m] = phi(m * dx);

    for (int k = 0; k < T_STEPS; ++k)
        u[k][0] = psi(k * dt);

    return u;
}

void calc_sheme(double **u, int ti, int xi) {
    u[ti + 1][xi] = u[ti][xi] - ((u[ti][xi] - u[ti][xi - 1])/dx + func(ti * dt, xi * dx)) * dt;
}

void calc_u(double **u, int size, int rank) {
    // long xi_segment = X_STEPS / size;
    // long xi_begin = rank * xi_segment;
    // long xi_end   = xi_begin + xi_segment;
    // xi_end = (xi_end > X_STEPS) ? X_STEPS : xi_end;
    // long tasks = xi_end - xi_begin;


    int xi_segment = X_STEPS / size;
    int shift = X_STEPS % size;

    int tasks = (rank == MAIN_PROC) ? xi_segment + shift : xi_segment;
    int xi_begin = (rank == MAIN_PROC) ? 0 : xi_segment * rank + shift;
    int xi_end = xi_begin + tasks;

    for (int ti = 0; ti < T_STEPS-1; ti++) {
        for (int xi = xi_begin + 1; xi < xi_end; xi++)
            calc_sheme(u, ti, xi);

        if (size > 1) {
            if (rank > 0) {
                MPI_Send(&u[ti + 1][xi_begin],     1, MPI_DOUBLE, rank - 1, 0, MPI_COMM_WORLD);
                MPI_Recv(&u[ti + 1][xi_begin - 1], 1, MPI_DOUBLE, rank - 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            }

            if (rank < size - 1) {
                MPI_Send(&u[ti + 1][xi_end - 1], 1, MPI_DOUBLE, rank + 1, 0, MPI_COMM_WORLD);
                MPI_Recv(&u[ti + 1][xi_end],     1, MPI_DOUBLE, rank + 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            }
        }

        MPI_Barrier(MPI_COMM_WORLD);
    }

    if (size > 1) {
        if (rank != MAIN_PROC)
            MPI_Send(&u[T_STEPS - 1][xi_begin], tasks, MPI_DOUBLE, MAIN_PROC, 0, MPI_COMM_WORLD);

        else {
            for (int proc = 1; proc < size; proc++) {
                // long xi_begin = proc * xi_segment;
                // long xi_end   = xi_begin + xi_segment;
                // xi_end = (xi_end > X_STEPS) ? X_STEPS : xi_end;
                // long tasks = xi_end - xi_begin;


                int xi_begin = xi_segment * proc + shift;
                int xi_end = xi_begin + ((proc == size - 1) ? xi_segment : xi_segment);
                long tasks = xi_end - xi_begin;

                MPI_Recv(&u[T_STEPS - 1][xi_begin], tasks, MPI_DOUBLE, proc, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            }

        }
    }
}

void print_u(double **u) {

    FILE *fp = fopen(DATA_F_PATH, "w");
    if(fp == NULL)
    {
        printf("Error occured while opening %s", DATA_F_PATH);
        return;
    }

    fprintf(fp, "ti;xi;t;x;u\n");

    for (int ti = 0; ti < T_STEPS; ti++) {
        double t = ti * dt;

        for (int xi = 0; xi < X_STEPS; xi++) {
            double x = xi * dx;

            fprintf(fp, "%d;%d;%lf;%lf;%lf\n", ti, xi, t, x, u[ti][xi]);
        }
    }

    fclose(fp);

}
int main(int argc, char **argv) {

    double **u = init_u();

    MPI_Init(&argc, &argv);

    int size, rank;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    calc_u(u, size, rank);

    if (rank == MAIN_PROC) {
        print_u(u);
    }

    MPI_Finalize();
}