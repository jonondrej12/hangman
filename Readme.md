# Šibenice (Hangman) – C++

Jednoduchá textová hra Šibenice napsaná v C++. Hra běží v konzoli a hráč hádá slovo postupným zadáváním písmen. Za každou špatnou odpověď se postupně vykresluje „panáček na šibenici“.

---

## Herní režimy

### 1. Hra pro jednoho hráče
- hráč hádá náhodné slovo
- lze zvolit obtížnost:
  - lehká
  - střední
  - těžká
- slova jsou načítána ze souborů podle obtížnosti

### 2. Hra pro dva hráče
- první hráč zadá slovo
- druhý hráč ho hádá

---

## Pravidla hry
- hráč hádá písmena
- špatné písmeno = další část šibenice
- hra končí:
  - uhodnutím slova
  - dokončením šibenice

---

## Struktura projektu

- `main.cpp`
  - řídí celou hru
  - menu, vstupy, průběh hry

- `word_manager.cpp / word_manager.h`
  - práce se slovy
  - výběr náhodného slova podle obtížnosti
  - kontrola hádaných písmen
  - podpora českých znaků

- `ui_console.cpp / ui_console.h`
  - vykreslování UI v konzoli
  - menu, šibenice, stav hry
  - validace vstupů

---

## Spuštění projektu

Spustitelný soubor se nachází ve složce `build`