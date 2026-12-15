#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include <pthread.h>

#define K 1024

uint64_t yerelS[16];
int64_t  yerelLmax[16];
uint64_t yerelNstar[16];
uint64_t yerelAdet[16];
double   yerelSure[16];
uint64_t yerelH[16][K];

uint64_t siradaki = 1;
pthread_mutex_t kilit = PTHREAD_MUTEX_INITIALIZER;

uint64_t N;
uint64_t C;

double simdi(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}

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

void *calis(void *arg) {
    int id = *(int *)arg;
    double t0 = simdi();

    while (1) {
        pthread_mutex_lock(&kilit);
        uint64_t bas = siradaki;
        siradaki = siradaki + C;
        pthread_mutex_unlock(&kilit);

        if (bas > N) {
            break;
        }
        uint64_t son = bas + C - 1;
        if (son > N) {
            son = N;
        }

        for (uint64_t n = bas; n <= son; n++) {
            uint32_t k = collatz_steps(n);
            yerelS[id] = yerelS[id] + k;
            yerelH[id][k] = yerelH[id][k] + 1;
            if ((int64_t)k > yerelLmax[id]) {
                yerelLmax[id] = k;
                yerelNstar[id] = n;
            } else if ((int64_t)k == yerelLmax[id] && n < yerelNstar[id]) {
                yerelNstar[id] = n;
            }
            yerelAdet[id] = yerelAdet[id] + 1;
        }
    }

    yerelSure[id] = simdi() - t0;
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Kullanim: %s N p C\n", argv[0]);
        return 1;
    }
    N = strtoull(argv[1], NULL, 10);
    int p = atoi(argv[2]);
    C = strtoull(argv[3], NULL, 10);
    if (p < 1 || p > 16 || C < 1) {
        fprintf(stderr, "p 1-16 arasi, C en az 1 olmali\n");
        return 1;
    }

    pthread_t th[16];
    int idler[16];
    for (int i = 0; i < p; i++) {
        idler[i] = i;
        yerelLmax[i] = -1;
    }

    double t0 = simdi();

    for (int i = 0; i < p; i++) {
        pthread_create(&th[i], NULL, calis, &idler[i]);
    }
    for (int i = 0; i < p; i++) {
        pthread_join(th[i], NULL);
    }

    int64_t Lmax = -1;
    uint64_t nstar = 0;
    uint64_t S = 0;
    static uint64_t H[K];

    for (int i = 0; i < p; i++) {
        S = S + yerelS[i];
        for (int k = 0; k < K; k++) {
            H[k] = H[k] + yerelH[i][k];
        }
        if (yerelLmax[i] > Lmax) {
            Lmax = yerelLmax[i];
            nstar = yerelNstar[i];
        } else if (yerelLmax[i] == Lmax && yerelNstar[i] < nstar) {
            nstar = yerelNstar[i];
        }
    }

    double sure = simdi() - t0;

    for (int i = 0; i < p; i++) {
        printf("is parcacigi %d: sayi=%" PRIu64 " sure=%.3f\n",
               i, yerelAdet[i], yerelSure[i]);
    }
    printf("N=%" PRIu64 " en uzun=%" PRIu64 " adim=%" PRId64
           " toplam=%" PRIu64 " sure=%.3f\n", N, nstar, Lmax, S, sure);

    FILE *f = fopen("histogram_dinamik.txt", "w");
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
