#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

#define MAX 1000000

int isPrime[MAX + 1];
int primePrefix[MAX + 1];
int divPrefix[MAX + 1];

void sieve() {
    for (int i = 2; i <= MAX; i++) isPrime[i] = 1;

    for (int i = 2; i * i <= MAX; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAX; j += i)
                isPrime[j] = 0;
        }
    }

    // prefix primova
    for (int i = 1; i <= MAX; i++)
        primePrefix[i] = primePrefix[i - 1] + isPrime[i];

    // prefix djeljivih s 7 ili 9
    for (int i = 1; i <= MAX; i++)
        divPrefix[i] = divPrefix[i - 1] + (i % 7 == 0 || i % 9 == 0);
}

int main() {
    sieve(); // priprema svega unaprijed samo jednom

    int n;
    scanf("%d", &n);

    int SMS[150];

    for (int i = 0; i < n; i++) {
        int a, b;
        scanf("%d %d", &a, &b);

        if (a > b) {
            int t = a; a = b; b = t;
        }

        int primes = primePrefix[b] - primePrefix[a - 1];
        int divs = divPrefix[b] - divPrefix[a - 1];

        SMS[i] = primes + divs;
    }

    // sortiranje
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (SMS[j] < SMS[i]) {
                int t = SMS[i];
                SMS[i] = SMS[j];
                SMS[j] = t;
            }
        }
    }

    // ispis
    for (int i = 0; i < n; i++) {
        if (i == 0) printf("%d", SMS[i]);
        else        printf(", %d", SMS[i]);
    }

    return 0;
}
