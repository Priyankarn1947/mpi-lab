//7th 
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    srand(time(NULL) + rank);
    int mangoes = (rand() % 10) + 1; // each picks 1-10 mangoes

    printf("Robot %d picked %d mangoes\n", rank, mangoes);

    int total = 0;
    MPI_Reduce(&mangoes, &total, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("\nTotal mangoes picked = %d\n", total);
    }

    MPI_Finalize();
    return 0;
}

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

//9
#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int dims[2] = {0, 0};
    MPI_Dims_create(size, 2, dims);

    int periods[2] = {0, 0};
    MPI_Comm cart;
    MPI_Cart_create(MPI_COMM_WORLD, 2, dims, periods, 1, &cart);

    int coords[2];
    MPI_Cart_coords(cart, rank, 2, coords);

    int up, down;
    MPI_Cart_shift(cart, 0, 1, &up, &down);

    printf("Rank %d at (%d,%d) up=%d down=%d\n", rank, coords[0], coords[1], up, down);

    MPI_Finalize();
    return 0;
}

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
