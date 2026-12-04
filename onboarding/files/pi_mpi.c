// pi_mpi.c: same sum, split across processes
#include <stdio.h>
#include <mpi.h>
int main(int argc, char **argv) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    long long N = 10000000000LL;
    double h = 1.0 / N, local = 0.0, pi, t0 = MPI_Wtime();
    for (long long i = rank; i < N; i += size) {
        double x = (i + 0.5) * h;  local += 4.0 / (1.0 + x * x);
    }
    MPI_Reduce(&local, &pi, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    if (rank == 0) printf("ranks=%d pi=%.10f time=%.2fs\n",
                          size, pi * h, MPI_Wtime() - t0);
    MPI_Finalize();  return 0;
}
