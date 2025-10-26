
//8
#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int data = 0;

    if (rank == 0) data = 50;
    MPI_Bcast(&data, 1, MPI_INT, 0, MPI_COMM_WORLD);
    printf("[rank %d] Broadcast value = %d\n", rank, data);

    int recv_scatter;
    int send_scatter[size];
    if (rank == 0)
        for (int i = 0; i < size; i++) send_scatter[i] = i + 1;

    MPI_Scatter(send_scatter, 1, MPI_INT, &recv_scatter, 1, MPI_INT, 0, MPI_COMM_WORLD);
    printf("[rank %d] Scatter value = %d\n", rank, recv_scatter);

    int myval = rank + 1;
    int gathered[size];
    MPI_Gather(&myval, 1, MPI_INT, gathered, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("Gathered: ");
        for (int i = 0; i < size; i++) printf("%d ", gathered[i]);
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}
