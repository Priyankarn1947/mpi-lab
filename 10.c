
//10
#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0) {
        int msg = 100;
        MPI_Send(&msg, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        printf("[Blocking] Rank 0 sent %d\n", msg);
    }
    if (rank == 1) {
        int recv;
        MPI_Recv(&recv, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("[Blocking] Rank 1 got %d\n", recv);
    }

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0) {
        int msg = 200;
        MPI_Request req;
        MPI_Isend(&msg, 1, MPI_INT, 1, 1, MPI_COMM_WORLD, &req);
        MPI_Wait(&req, MPI_STATUS_IGNORE);
        printf("[Nonblocking] Rank 0 send done\n");
    }
    if (rank == 1) {
        int recv;
        MPI_Request req;
        MPI_Irecv(&recv, 1, MPI_INT, 0, 1, MPI_COMM_WORLD, &req);
        MPI_Wait(&req, MPI_STATUS_IGNORE);
        printf("[Nonblocking] Rank 1 received %d\n", recv);
    }

    MPI_Finalize();
    return 0;
}
