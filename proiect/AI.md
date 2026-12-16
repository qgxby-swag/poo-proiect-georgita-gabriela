# Folosirea asistentului AI (`AI.md`)

## 15. Cele mai importante 5 cereri (prompturi)
1. *"de ce folosesc virtual?"* — Am întrebat de ce pun `virtual` la metode și la destructorul din `Zbor`, ca să înțeleg cum funcționează polimorfismul și ștergerea corectă a obiectelor.
2. *"la ce ajuta static?"* — Am vrut să știu simplu ce face `static int numarZboruri` și `getNumarZboruri()`, adică de ce ține un singur contor pentru toate zborurile.
3. *"cum fac curataInput()?"* — Am cerut să văd cum se scrie `curataInput()` și cum deblochează `cin.clear()` și `cin.ignore(...)` citirea când se scrie ceva greșit de la tastatură.
4. *"ce face override?"* — Am întrebat de ce scriu `override` la `pretFinal()` și `afiseaza()` în `ZborIntern` și `ZborInternational`.
5. *"cum fac sa trimit in github?"* — Am vrut să știu simplu cum se trimit fișierele și commit-urile din folderul proiectului în repository-ul de pe GitHub.

## 16. Greseala / nepotrivire observata si corectata
În lucrul cu pointeri la clasa de bază (`vector<Zbor*>`) și alocare dinamică (`new`), o capcană tipică în C++ este să uiți destructorul `virtual ~Zbor()` sau să nu eliberezi pointerii când ștergi un zbor / la distrugerea lui `Aeroport`, ceea ce lasă memorie neeliberată și împiedică distrugerea corectă a obiectelor derivate (`ZborIntern`, `ZborInternational`). Am verificat și m-am asigurat că există `virtual ~Zbor()`, `delete` la ștergere și eliberare completă în `~Aeroport()`, plus curățarea bufferului de intrare cu `curataInput()`.

## 17. Ce am invatat lucrând cu asistentul AI
Lucrând cu asistentul AI la acest proiect, am înțeles mai bine cum se leagă noțiunile de POO (moștenire, polimorfism, destructori virtuali, membri statici, validări și lucrul cu fișiere) într-un program complet și cum să pregătesc documentația și încărcarea proiectului pe GitHub.