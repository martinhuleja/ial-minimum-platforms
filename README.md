# Minimum Platforms Problem

V této složce se nachází řešení Minimum Platforms Problem z [www.geeksforgeeks.org](https://www.geeksforgeeks.org/problems/minimum-platforms-1587115620/1).

## Závislosti

**GNU Make, GCC, Python 3 (+ externí knihovna `matplotlib`)** a standardní knihovny jazyků C a Python. Závislosti odpovídají konfiguraci serveru `merlin.fit.vut.cz`.

## Testování funkcionality programu

K otestování funkcionality stačí použít příkaz **`make graphs`**, který provede tyto kroky:

- zkompiluje program
- vygeneruje testovací data použitá v algoritmech
- provede měření vstupních dat nad naivním i optimalizovaných řešením s náhodnými i seřazenými testovacími daty
- změřený čas vykonávání algoritmů zapíše do souborů output/*.csv
- pomocí python scriptu vygeneruje grafy jako output/*.pdf

Testování trvá zhruba minutu. Pro snížení času je možné snížit velikost vstupů v [main.c](src/main.c#L35) na řádku 35. \
`make graphs` funguje nezávisle použitém operačním systému nebo shellu.

---

Zadání úlohy a podrobnosti k řešení a jsou popsány v [technické zprávě](technicka-zprava.pdf).
