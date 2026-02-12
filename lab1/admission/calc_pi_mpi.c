#include <mpi.h>
// #include <iostream>
#include <stdio.h>

int MAX = 100;
int main(int argc, char** argv) {

    // int rank, size, n, i, ibeg, iend;
    // MPI_Init(&argc, &argv);

    // MPI_Comm_size(MPI_COMM_WORLD, &size);
    // MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    // n=(MAX)/size+1;
    // ibeg=rank*n;
    // iend=ibeg+n;
    // iend = (iend > MAX) ? MAX : iend;
    // //printf ("size=%d, n=%d, ibeg=%d, iend=%d, elem=%d\n", size, n, ibeg, iend, iend-ibeg);
    // for(i=ibeg; i<((iend>MAX)?MAX:iend); i++);
    //     //printf ("process %d, %d^2=%d\n", rank, i, i*i);

    const int steps_amount = 1000;
    const double dx = 1/(double)steps_amount;

    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Status status;

    double x  = 0.;
    double pi = 0.;
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    long n = steps_amount / size + 1;
    long step_begin = rank * n;
    long step_end   = step_begin + n;
    step_end = (step_end > steps_amount) ? steps_amount : step_end;

    //printf ("size=%d, n=%ld, ibeg=%ld, iend=%ld, elem=%ld\n", size, n, step_begin, step_end, step_end-step_begin);
    
    for(long i=step_begin; i<step_end; i++) {
        x = (i + 0.5)*dx;
        pi += 4.0/(1.+ x*x);
    }
    pi *= dx;

    //printf ("process %d: pi=%lf\n", rank, pi);
    if (rank != 0) {
        MPI_Send(&pi, 1, MPI_DOUBLE, 0, 1111, MPI_COMM_WORLD);
        printf ("process %d sended pi=%lf\n", rank, pi);
    }
    else {
        double ext_pi = 0.;

        for (int i=1; i < size; i++) {
            MPI_Recv(&ext_pi, 1, MPI_DOUBLE, i, 1111, MPI_COMM_WORLD, &status);
            printf ("process %d recieved from %d pi=%lf\n", rank, i, pi);
            pi += ext_pi;
        }
        printf ("process %d: resulted pi=%lf\n", rank, pi);
    }
    MPI_Finalize();
    return 0;
}


int main(int argc, char **argv) {
    double time_start, time_finish, tick;
    int rank, i, len;
    char name[MPI_MAX_PROCESSOR_NAME+1];
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Get_processor_name(name, &len);
    
    MPI_Finalize();
 }