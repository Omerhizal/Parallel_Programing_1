# Collatz (3n+1) - Paralel Hesaplama Vize Ödevi

Öğrenci: Ömer Barış Hızal - 213405033

## Dosyalar
- seri.c : seri çözüm
- pthread_blok.c : Pthreads, blok bölüştürme
- pthread_dinamik.c : Pthreads, dinamik dağıtım (mutex ile ortak sayaç)
- openmp.c : OpenMP çözümü
- Makefile, rapor.pdf, sunum.pdf

## Derleme
    make          # dört programı da derler (-Wall -Wextra -O2)
    make clean    # derlenmiş dosyaları siler

Gerekenler: Linux, gcc, make.

## Çalıştırma
    ./seri N
    ./pthread_blok N p            # p: iş parçacığı sayısı (1-16)
    ./pthread_dinamik N p C       # C: parça büyüklüğü
    OMP_NUM_THREADS=p ./openmp N  # p: iş parçacığı sayısı

Örnekler:

    ./seri 1000000
    ./pthread_blok 1000000 4
    ./pthread_dinamik 1000000 4 1000
    OMP_NUM_THREADS=8 ./openmp 1000000

## Çıktı
Her program tek satır yazar:

    N=1000000 en uzun=837799 adim=524 toplam=131434424 sure=0.170

Pthreads sürümleri ayrıca her iş parçacığının işlediği sayı adedini ve çalışma süresini yazar.
Histogram (adım sayısı, sayı adedi) ayrı bir metin dosyasına yazılır:
histogram.txt (seri), histogram_blok.txt, histogram_dinamik.txt, histogram_openmp.txt.

## Doğrulama değerleri
| N | n* | Lmax | S |
|---|---|---|---|
| 10 | 9 | 19 | 67 |
| 1000 | 871 | 178 | 59542 |
| 1000000 | 837799 | 524 | 131434424 |
