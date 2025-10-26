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

