# Instrukcja uruchomienia (Linux / WSL)

## 1. Wstęp
Ten krótki poradnik poprowadzi Cię krok po kroku, jak poprawnie skompilować i uruchomić program liczący pary liczb bliźniaczych przy wykorzystaniu OpenMP. 

Do działania wykorzystywany jest tzw. WSL (Windows Subsystem for Linux), co z punktu widzenia terminala sprawia, że pracujesz zwyczajnie na systemie Linux. 

## 2. Przygotowanie środowiska i kompilacja
Aby skorzystać z OpenMP w programie napisanym w C (i go skompilować), zazwyczaj używamy kompilatora `gcc` dodając na zewnątrz flagę `-fopenmp`. 

Kod opiera się częściowo na kodzie z poprzednich laboratoriów (`utility.h` i sposób przekazywania parametrów w linii poleceń). 

Otwórz terminal wewnątrz katalogu w WSL (lub VS Code połączonym z WSL) i wklej następujące polecenie polecenie:
```bash
gcc -O3 -fopenmp sample.c -o twin_primes -lm
```

**Co robią konkretne elementy powyższej komendy?**
* `gcc` - Podstawowy kompilator języka C.
* `-O3` - Poziom optymalizacji, kod wykona się tak szybko, jak to tylko możliwe.
* `-fopenmp` - Informuje kompilator, by uwzględnił flagi i biblioteki OpenMP, dając nam możliwość zrównoleglenia programu. 
* `sample.c` - Zmodyfikowany przez nas główny program w środowisku (zawierający funkcję `main`).
* `-o twin_primes` - Ustawia wyjściową nazwę naszego programu binarnego.
* `-lm` - (Tzw. Linker) Linkuje bibliotekę matematyczną C, np. na wypadek operacji matematycznych. 

## 3. Uruchamianie

Program przyjmuje argumenty, bo parsowane są struktury z `utility.h`. 
Logika poprzednich poleceń wymaga przekazania **dwóch atrybutów**: `limit` (do jakiej liczby zliczać) oraz `znacznik` (tag wypisywany przy mierzeniu czasu).

W zależności od powierzonych zasobów procesora określ ile wątków (np. 4) chcesz przydzielić do pracy narzutem środowiska (używając `OMP_NUM_THREADS` na początku wykonania):
```bash
OMP_NUM_THREADS=4 ./twin_primes 1000000 Test_4watki
```

**Co robi ta linia?**
* `OMP_NUM_THREADS=4` - Narzuca programowi zmienną środowiskową mówiącą, ile wątków ma wykorzystać system operacyjny do pracy w OpenMP.
* `./twin_primes` - Uruchamia napisany przez nas program, który został przed chwilą zbudowany.
* `1000000` - Nasz pierwszy argument - Przeszukuje i liczy od liczby zero aż do miliona - czy są bliźniacze. 
* `Test_4watki` - Drugi argument odpowiadający markerowi wyświetlonemu na końcu pomiaru. 
