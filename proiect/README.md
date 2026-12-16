# Sistem de gestiune a zborurilor unei companii aeriene (POO)

## Descrierea temei
Aplicatie consola in C++ pentru gestionarea zborurilor unei companii aeriene. Programul incarca zborurile dintr-un fisier text (`date.in`), permite afisarea, adaugarea, cautarea, modificarea pretului, stergerea, afisarea statisticilor si salvarea unui raport (`raport.out`), validand datele introduse de utilizator.

## Clase si relatii intre ele
- **`Zbor` (clasa de baza):** retine datele comune (`cod`, `destinatie`, `pret` in `protected`) si contorul static `numarZboruri` (`private`). Include constructori (cu valori implicite si constructor de copiere), destructor `virtual`, getteri `const`, setteri cu validare, metode supraincarcate `schimbaPret` si metode virtuale `pretFinal()` si `afiseaza()`.
- **`ZborIntern` (clasa derivata public din `Zbor`):** adauga `taxaInterna` si redefine (`override`) `pretFinal()` si `afiseaza()`.
- **`ZborInternational` (clasa derivata public din `Zbor`):** adauga `taxaExterior` si redefine (`override`) `pretFinal()` si `afiseaza()`.
- **`Aeroport` (clasa de gestiune):** *contine* (`compozitie/agregare` prin `vector<Zbor*>`) obiecte alocate dinamic de tip `Zbor*`, gestionand operatiile asupra flotei, citirea din fisier, statisticile, raportul si eliberarea memoriei in destructor.

## Instructiuni de compilare si rulare
Cu `g++` (din terminal, in folderul proiectului):
g++ -std=c++17 -Wall -Wextra main.cpp -o aeroport.exe
./aeroport.exe
Sau in **Code::Blocks**: deschizi proiectul cu `main.cpp` si `date.in` in acelasi folder si apesi **Build and run** (`F9`).

## Exemplu de rulare
Continut `date.in`:
INTERN RO101 Bucuresti 65 10
INTERNATIONAL RO312 Roma 120 35

Exemplu interactiune in consola:
Incarcate 2 zboruri din date.in.

1. Afisare
2. Adaugare
3. Cautare
4. Modificare pret
5. Stergere
6. Statistici
7. Salvare raport
0. Iesire
Optiune: 1
1. Intern RO101        -> Bucuresti ->Pret de Baza: 65 + Taxa: 10 = 75 EUR
2. International RO312 -> Roma ->Pret de Baza: 120 + Taxa ext: 35 = 155 EUR
