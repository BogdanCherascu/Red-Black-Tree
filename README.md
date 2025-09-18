# 🌳 Red-Black Tree Implementation in C++

## 📌 Descriere
Acest proiect reprezintă o implementare completă a **Arborilor Red-Black (Red-Black Trees)** în C++.  
Un arbore Red-Black este o structură de date auto-echilibrată, care menține echilibrul prin reguli stricte legate de culorile nodurilor și rotații, asigurând o complexitate de **O(log n)** pentru:
- Inserare
- Ștergere
- Căutare

Programul oferă un **meniu interactiv** pentru a lucra cu arborele, permițând utilizatorului să insereze, caute, șteargă și să vizualizeze datele.

---

## ⚙️ Funcționalități
- **Inserare** de elemente în arbore.
- **Căutare** a unei valori.
- **Ștergere** a unei valori, menținând proprietățile arborelui Roșu-Negru.
- **Traversări** ale arborelui:
  - In-order
  - Pre-order
  - Post-order
- **Meniu interactiv** în consolă.

---

## 📖 Exemplu de utilizare
```
--- MENIU ---
1. Inserare
2. Cautare
3. Stergere
4. Afisare
5. Iesire
Alege optiunea: 1
Cate numere doresti sa inserezi? 3
Numar 1: 10
Numar 2: 5
Numar 3: 20

--- MENIU ---
4. Afisare
Alege optiunea: 1
5B 10B 20R
```
(*Valorile sunt urmate de litera `R` sau `B`, indicând culoarea nodului.*)

---

## 📚 Teorie pe scurt
Arborii Roșu-Negru respectă 5 proprietăți fundamentale:
1. Fiecare nod este fie roșu, fie negru.
2. Rădăcina este întotdeauna neagră.
3. Toate frunzele (NIL) sunt negre.
4. Nodurile roșii nu pot avea copii roșii.
5. Orice drum de la rădăcină la o frunză NIL conține același număr de noduri negre.
