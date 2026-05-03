# Zliczanie liczb bliźniaczych przy użyciu OpenMP - Wyjaśnienie Kodu

Poniżej znajduje się kod wraz z wyjaśnieniem niemalże linijki po linijce, aby można było jako student łatwo zrozumieć przebieg oraz implementację z użyciem OpenMP.

```c
#include "previous-lab-solution/utility.h" // Załącza funkcje pomocnicze do parsowania argumentów wejściowych oraz pomiaru czasu z zeszłych ćwiczeń 
#include <stdio.h>                         // Standardowa biblioteka wejścia/wyjścia (drukowanie na ekran np. poprzez "printf").
#include <stdlib.h>                        // Biblioteka standardowa używana do pracy z pamięcią i konwersjami.
#include <omp.h>                           // GŁÓWNA bibiloteka OpenMP. Dodaje środowisko pracy do otwierania liczby dostępnych wątków lub m.in. pobierania ich numeru.
#include <math.h>                          // Biblioteka z regułami matematycznymi w C (w tej aplikacji rzadziej wykorzystywana, ale dodana zabezpieczająco).

// Funkcja sprawdzająca czy liczba jest pierwsza
int is_prime(long n) {
    if (n <= 1) return 0;                       // Z definicji matematyki, liczby poniżej i włącznie 1 nie są liczbami pierwszymi. (Zwraca "fałsz").
    if (n <= 3) return 1;                       // 2 i 3 są pierwsze (Zwraca "prawdę").
    if (n % 2 == 0 || n % 3 == 0) return 0;     // Odrzuca liczby podzielne precyzyjnie przez 2 lub 3 aby unikać zbędnych weryfikacji pętlą.
    
    // Główna pętla weryfikująca liczbę - zaczyna skakać o '6 ' - to zoptymalizowany typ szukania modulo aby zbadać trudniejsze przypadki by ominąć zbędna pracę
    for (long i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {   
            return 0;                           // Jeśli na jakiejkolwiek drodze była podzielna oznacza że to NIE jest prime (0).
        }
    }
    return 1; // Przetrwała szukanie i nigdzie jej reszta nie wynosiła zera - liczba pierwsza!
}

int main(int argc, char **argv) {
    Args ins__args;                             // Konstrukcja instancji struktury z poprzedniego labu `utility.h` aby pobierać argumenty 
    
    // parseArgs w argumencie 'arg' zapisze nasz N, a do licznika czasu w stringu 'marker' użyje tagu.
    parseArgs(&ins__args, &argc, argv);

    long limit = ins__args.arg;                 // Pobiera przekazany z argumentów pierwszy argument polecenia (limit np. 10000)
    long twin_primes_count = 0;                 // Zaczyna początkową konfigurację liczebnika aby zsumować finalnie trafienia par

    struct timeval ins__tstart, ins__tstop;     // Tworzy odpowiednio zmienne czasowe aby przechować czas

    // Start pomiaru czasu algorytmu (odpala to wątek 'master') 
    gettimeofday(&ins__tstart, NULL);

    // KLAUZULA RÓWNOLEGŁA OPENMP
    // '#pragma omp parallel for' rozbija poniższą główną pętle automatycznie na wszystkie wątki podziałem pracy
    // KLAUZULA REDUCTON: 'reduction(+:twin_primes_count)' to specjalna funkcja. Gdyby jej nie było, dużo wątków by nadpisywało tą zmienną w tym samym czasie. Redukcja daje każdemu wątkowi prywatną kopię tej zmiennej "zero", sumując ją NA SAM KONIEC ze wszystkimi kopiami aby wynik był w pełni zgodny. 
    // KLAUZULA SCHEDULE: '(dynamic)' znaczy tylko tyle że wątek np. dostający cięższe i większe cyfry pod koniec mógłby zablokować i marnować postój procesora na koniec. Ten znacznik mówi: ten kto ma wole moce na nowo wznawia prośbę o branie nowego paska liczb by nikt "nie leżał w miejscu czekając pod koniec roboty". 
    #pragma omp parallel for reduction(+:twin_primes_count) schedule(dynamic)
    
    for (long i = 3; i <= limit - 2; i += 2) {  // Iterujemy co 2 zaczynając od '3'. Cyfry parzyste i tak tuż obok na pewno nie dałby pary pierwszej. Więc redukujemy iteracje z góry.
        if (is_prime(i) && is_prime(i + 2)) {   // Ostatni z bloków - W JEDNEJ linijce z wykorzystaniem logiki matematycznej i "&&" sprawdzamy czy np. '5' a zarazem '5+2' czyli 7 to prime! 
            twin_primes_count++;                // Tak, prawda! Znaleziony został "bliźniak prime". Powiększamy zmienną pod aktualny wątek o +1!
        }
    }

    // Oznacz zatrzymanie zegarka mierzącego proces 
    // Po zamknięciu '#pragma' komenda OpenMP upewnia się by żaden z wątków nic już nie robił i poczekał (ang. barier) zanim odda czas do zewnątrz. 
    gettimeofday(&ins__tstop, NULL);
    
    // Klasyczny display z C do przekazania wyniku użytkownikowi korzystając z `%ld` (long argument format) 
    printf("Wykryto %ld par liczb blizniaczych w zakresie do %ld.\n", twin_primes_count, limit);
    
    // Gotowiec ułatwiający wypis do strukturalnego licznika mikrosekund napisanego przez wykładowce by wydrukować czas! 
    ins__printtime(&ins__tstart, &ins__tstop, ins__args.marker);

    return 0; // Return sukces - zamknięcie bezpieczne aplikacji OpenMP.
}
```
