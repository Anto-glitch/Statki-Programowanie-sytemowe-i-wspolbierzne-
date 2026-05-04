#!/bin/bash

# Sprawdzenie czy plik źródłowy istnieje
if [ ! -f statki.c ]; then
    echo "Błąd: Nie znaleziono pliku statki.c"
    exit 1
fi

echo "Kompilacja programu statki..."
# Flaga -pthread jest niezbędna dla tego kodu!
gcc -Wall -pthread -o statki statki.c

if [ $? -eq 0 ]; then
    echo "Kompilacja zakończona sukcesem."
    echo "Uruchom wpisując: ./statki"
else
    echo "Wystąpił błąd podczas kompilacji."
fi