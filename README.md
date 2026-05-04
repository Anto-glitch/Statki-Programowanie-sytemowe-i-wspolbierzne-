STATKI - PROGRAMOWANIE SYSTEMOWE I WSPOLBIERZNE
1. KONCEPCJA REALIZACJI PROBLEMU
   Program jest rozwiązaniem problemu synchronizacji dostępu do ograniczonych
   zasobów w środowisku wielowątkowym. Symuluje działanie portu morskiego,
   w którym statki (wątki) rywalizują o dwa typy zasobów.

Główne założenia modelu:

A. Zasoby i Ograniczenia:

- Holowniki (Available Tugs): Zasób dynamiczny (ilość: 4). Służą
  tylko do wpłynięcia/wypłynięcia).
- Miejsca w porcie (Available Place): Zasób statyczny (ilość: 2).
  Służą do postoju statku.

B. Wątki:
Program tworzy 3 wątki (Statek 1, 2, 3). Każdy statek ma inne
zapotrzebowanie na holowniki (określone przez zmienną lokalną
wątku):

- Statek 1: wymaga 2 holowników.
- Statek 2: wymaga 3 holowników.
- Statek 3: wymaga 4 holowników.

C. Mechanizm Synchronizacji:
Zastosowano podejście oparte na semaforach:

- Mutexy (`pthread_mutex_t`): Gwarantują wyłączny dostęp do zmiennych
  liczących zasoby (`available_tugs`, `available_place`). Chronią przed
  sytuacją wyścigu (race condition).
- Zmienne Warunkowe `pthread_cond_t`: Realizują mechanizm pasywnego
  czekania.
  - Jeśli brak zasobów: wątek zasypia `pthread_cond_wait`, zwalniając
    tymczasowo mutex.
  - Zwolnienie zasobów: wątek zwalniający budzi oczekujących
    `pthread_cond_broadcast`.

D. Logika Manewru:
Aby wpłynąć do portu, statek zazwyczaj musi:

1.  Pobrać holowniki (czeka w kolejce, jeśli ich brak).
2.  Zająć miejsce w porcie (czeka, jeśli port pełny).
3.  Oddać holowniki (statek stoi przy kei).
    Po postoju (`sleep`) procedura jest odwracana przy wypływaniu.

4.  INSTRUKCJA URUCHOMIENIA

---

Wymagania:

- System operacyjny z rodziny Unix/Linux.
- Kompilator GCC z obsługą biblioteki pthread.

Kompilacja:
Należy użyć dołączonego skryptu
Nadaj uprawnienia i uruchom:
$ chmod +x make.sh
$ ./make.sh
