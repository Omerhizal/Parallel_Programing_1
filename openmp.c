#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <omp.h>

#define K 1024

uint32_t collatz_steps(uint64_t n) {
    uint32_t k = 0;
    while (n != 1) {
        if (n % 2 == 0) {
            n = n / 2;
        } else {
            n = 3 * n + 1;
        }
        k++;
    }
    return k;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Kullanim: %s N\n", argv[0]);
        return 1;
    }
    uint64_t N = strtoull(argv[1], NULL, 10);

    uint64_t S = 0;
    uint64_t H[K];
    for (int k = 0; k < K; k++) {
        H[k] = 0;
    }
    int64_t Lmax = -1;
    uint64_t nstar = 0;

    double t0 = omp_get_wtime();

    #pragma omp parallel for default(none) shared(N, Lmax, nstar) reduction(+:S, H[0:K])
    for (uint64_t n = 1; n <= N; n++) {
        uint32_t k = collatz_steps(n);

        S = S + k;
        H[k] = H[k] + 1;

        int64_t okunan;
        #pragma omp atomic read
        okunan = Lmax;

        if ((int64_t)k >= okunan) {
            #pragma omp critical
            {
                if ((int64_t)k > Lmax || ((int64_t)k == Lmax && n < nstar)) {
                    Lmax = k;
                    nstar = n;
                }
            }
        }
    }

    double sure = omp_get_wtime() - t0;

    printf("N=%" PRIu64 " en uzun=%" PRIu64 " adim=%" PRId64
           " toplam=%" PRIu64 " sure=%.3f\n", N, nstar, Lmax, S, sure);

    FILE *f = fopen("histogram_openmp.txt", "w");
    if (f == NULL) {
        fprintf(stderr, "dosya acilamadi\n");
        return 1;
    }
    for (int k = 0; k < K; k++) {
        if (H[k] > 0) {
            fprintf(f, "%d %" PRIu64 "\n", k, H[k]);
        }
    }
    fclose(f);
    return 0;
}
