CC = gcc
CFLAGS = -Wall -Wextra -O2

all: seri pthread_blok pthread_dinamik openmp

seri: seri.c
	$(CC) $(CFLAGS) seri.c -o seri

pthread_blok: pthread_blok.c
	$(CC) $(CFLAGS) -pthread pthread_blok.c -o pthread_blok

pthread_dinamik: pthread_dinamik.c
	$(CC) $(CFLAGS) -pthread pthread_dinamik.c -o pthread_dinamik

openmp: openmp.c
	$(CC) $(CFLAGS) -fopenmp openmp.c -o openmp

clean:
	rm -f seri pthread_blok pthread_dinamik openmp

.PHONY: all clean
