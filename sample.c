#include "previous-lab-solution/utility.h"
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <math.h>

// Funkcja sprawdzająca czy liczba jest pierwsza
int is_prime(long n) {
    if (n <= 1) return 0;
    if (n <= 3) return 1;
    if (n % 2 == 0 || n % 3 == 0) return 0;
    for (long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char **argv) {
    Args ins__args;
    // parseArgs pochodzi z utility.h (z poprzedniego labu)
    parseArgs(&ins__args, &argc, argv);

    // Limit górny i zmienna na zliczone pary
    long limit = ins__args.arg; 
    long twin_primes_count = 0;

    struct timeval ins__tstart, ins__tstop;

    // Start pomiaru czasu
    gettimeofday(&ins__tstart, NULL);

    // Przetwarzanie równoległe OpenMP z uwzględnieniem redukcji i dynamicznego przydziału
    #pragma omp parallel for reduction(+:twin_primes_count) schedule(dynamic)
    for (long i = 3; i <= limit - 2; i += 2) {
        if (is_prime(i) && is_prime(i + 2)) {
            twin_primes_count++;
        }
    }

    // Stop pomiaru czasu i wypisanie
    gettimeofday(&ins__tstop, NULL);
    
    printf("Wykryto %ld par liczb blizniaczych w zakresie do %ld.\n", twin_primes_count, limit);
    ins__printtime(&ins__tstart, &ins__tstop, ins__args.marker);

    return 0;
}