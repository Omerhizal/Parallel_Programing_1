#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>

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

    uint64_t Lmax = 0;
    uint64_t nstar = 1;
    uint64_t S = 0;
    static uint64_t H[K];

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    for (uint64_t n = 1; n <= N; n++) {
        uint32_t k = collatz_steps(n);

        S = S + k;

        if (k < K) {
            H[k] = H[k] + 1;
        }

        if (k > Lmax) {
            Lmax = k;
            nstar = n;
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double sure = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) * 1e-9;

    printf("N=%" PRIu64 " en uzun=%" PRIu64 " adim=%" PRIu64
           " toplam=%" PRIu64 " sure=%.3f\n", N, nstar, Lmax, S, sure);

    FILE *f = fopen("histogram.txt", "w");
    if (f == NULL) {
        fprintf(stderr, "histogram.txt acilamadi\n");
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
