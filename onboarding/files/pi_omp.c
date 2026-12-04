// pi_omp.c: pi = area under 4/(1+x*x) from 0 to 1
#include <stdio.h>
#include <omp.h>
int main(void) {
    long long N = 10000000000LL;
    double h = 1.0 / N, sum = 0.0, t0 = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum)
    for (long long i = 0; i < N; i++) {
        double x = (i + 0.5) * h;
        sum += 4.0 / (1.0 + x * x);
    }
    printf("threads=%d pi=%.10f time=%.2fs\n",
           omp_get_max_threads(), sum * h, omp_get_wtime() - t0);
    return 0;
}
