#include <stdio.h>
#include "mpi.h"

const int DATA_SIZE = 10000;
const int COMM_ITER = 10000;

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int data[DATA_SIZE] = {};
    for (int i = 0; i < DATA_SIZE; i++) {
        data[i] = 0xBEAF;
    }
    int recv_data[DATA_SIZE] = {};

    if (rank == 0) {
        double time_start = MPI_Wtime();
        for (int i = 0; i < COMM_ITER; i++) {
            MPI_Send(data, DATA_SIZE, MPI_INT, 1, 1111, MPI_COMM_WORLD);
            MPI_Recv(recv_data, DATA_SIZE, MPI_INT, 1, 1111, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        double time_finish = MPI_Wtime();

        double avg_time = (time_finish - time_start) / COMM_ITER; //sec
        printf ("Test data length: %d * sizeof(int)\n", DATA_SIZE);
        printf ("Average communication time (%d measurements): %.2lf us\n", COMM_ITER, avg_time  * 1000000);
    }

    if (rank == 1) {
        for (int i = 0; i < COMM_ITER; i++) {
            MPI_Recv(recv_data, DATA_SIZE, MPI_INT, 0, 1111, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            MPI_Send(data, DATA_SIZE, MPI_INT, 0, 1111, MPI_COMM_WORLD);
        }
    }

    //printf ("time_start=%lf, time_finish=%lf\n",time_start, time_finish);
    MPI_Finalize();
    return 0;
}