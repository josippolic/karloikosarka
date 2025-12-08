#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAXV 1000001

int isPrime[MAXV + 1];
int primePrefix[MAXV + 1];
int div79Prefix[MAXV + 1];

void sieve() {
    for (int i = 2; i <= MAXV; i++) isPrime[i] = 1;

    for (int i = 2; i * i <= MAXV; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAXV; j += i)
                isPrime[j] = 0;
        }
    }
}

// prefix suma prostih brojeva
void buildPrimePrefix() {
    primePrefix[0] = 0;
    for (int i = 1; i <= MAXV; i++)
        primePrefix[i] = primePrefix[i - 1] + isPrime[i];
}

// prefix suma brojeva djeljivih s 7 ili 9
void buildDiv79Prefix() {
    div79Prefix[0] = 0;
    for (int i = 1; i <= MAXV; i++) {
        int add = (i % 7 == 0 || i % 9 == 0);
        div79Prefix[i] = div79Prefix[i - 1] + add;
    }
}

int main() {
    sieve();
    buildPrimePrefix();
    buildDiv79Prefix();

    int N;
    scanf("%d", &N);

    int *results = (int*)malloc(N * sizeof(int));

    for (int k = 0; k < N; k++) {
        int a, b;
        scanf("%d %d", &a, &b);

        if (a > b) { int t = a; a = b; b = t; }

        int Pp = primePrefix[b] - primePrefix[a - 1];
        int Pd = div79Prefix[b] - div79Prefix[a - 1];

        results[k] = Pp + Pd;
    }

    // sortiranje rezultata
    for (int i = 0; i < N - 1; i++) {
        for (int j = i + 1; j < N; j++) {
            if (results[i] > results[j]) {
                int t = results[i];
                results[i] = results[j];
                results[j] = t;
            }
        }
    }

    // ispis
    for (int i = 0; i < N; i++) {
        printf("%d", results[i]);
        if (i != N - 1) printf(", ");
    }

    free(results);
    return 0;
}
