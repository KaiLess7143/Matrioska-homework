<!-- Copyright PCLP Team, 2026 -->

# Checkerul temei Matrioșka

Arhiva checkerului conține toate cele **71 de teste** ale temei. Pe vmchecker-next rulează aceeași
suită, cu aceeași configurație și același punctaj. Stilul și README-ul se verifică și la corectarea
manuală. Lista testelor, cu obiectivul fiecăruia, este în `tasks/matrioska/tests/README.md`;
Matrioșka Studio este descris în `README-studio.md`.

- [Instalare](#instalare)
- [Utilizare](#utilizare)
- [Un singur test: `run_test`](#un-singur-test-run_test)
- [Makefile și arhiva temei](#makefile-și-arhiva-temei)
- [Verdictele checkerului](#verdictele-checkerului)
- [Fișierele unui test](#fișierele-unui-test)

## Instalare

Checkerul rulează pe Linux (mașina virtuală PCLP, Ubuntu 24.04 sau WSL2). Are nevoie de `gcc`,
`make`, `perl`, `valgrind`, Python 3 (cel puțin 3.6) și pachetul Python `recordclass`. Scriptul
`install` le instalează pe toate. Rulați-l **ca utilizatorul vostru, fără `sudo`**:

```shell
./install
```

Scriptul cere singur parola pentru `apt-get` și instalează `recordclass` pentru utilizatorul
curent (`pip3 install --user`). Nu rulați `sudo ./install`: așa, `recordclass` ajunge la
utilizatorul `root`, iar `./check` nu mai pornește pentru voi. Dacă scriptul eșuează, instalați
manual pachetele din el.

## Utilizare

Copiați sursele și Makefile-ul în directorul checkerului (sau dezarhivați checkerul lângă ele),
apoi:

```shell
./check
```

`./check` verifică dependențele, compilează cu `make build`, rulează toate cele 71 de teste (fiecare
și sub Valgrind), verifică stilul cu `checkpatch` și existența README-ului, apoi rulează
`make clean`. Un fragment din ieșirea pentru o soluție completă:

```text
+++++ check_deps ...
system               - Linux
gcc                  - installed
	version: gcc (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0
...
+++++ make_build ...
----- make_build
	+++++ running task matrioska (80p) ...

		+++++ running test 00-matrioska
			running test       - OK
			running check      - OK
			running valgrind   - OK
		----- running test 00-matrioska - grade 1/1
...
	----- running task matrioska - grade 80/80

+++++ running check_style (10p)...
No coding style errors automatically detected (tests points 79.99999999999999/80). Final points are given after manual grading.
----- running check_style - grade 10/10

+++++ running check_readme (5p) ...
Found non-empty 'README'!
----- running check_readme - NO grade given yet, final points are given after manual grading.

Total: 90/100 (README points will be given after manual grading)
```

Punctajul maxim afișat local este 90/100: README-ul (10 puncte) se notează doar la corectarea
manuală. `./check --help` arată opțiunile.

## Un singur test: `run_test`

```shell
make build
python3 tasks/matrioska/run_test 05              # doar testul 05
python3 tasks/matrioska/run_test 05 --valgrind   # testul 05, și sub Valgrind
python3 tasks/matrioska/run_test --first-failure # testele în ordine, până la primul care pică
```

`run_test` aplică aceleași reguli ca `./check`: același director de lucru, aceleași limite, același
verificator. Primele 24 de teste introduc câte o comandă sau variantă nouă, deci `--first-failure`
vă spune, de obicei, ce trebuie implementat în continuare.

## Makefile și arhiva temei

Copiați exemplul: `cp Makefile.example Makefile`. Dacă lipsește `Makefile`, checkerul se oprește cu
`Makefile is missing!` și punctajul 0. Regulile:

- **build** compilează sursele cu `gcc -Wall -Wextra -std=c99` și produce executabilul `matrioska`;
- **clean** șterge ce a produs `build`;
- **pack** creează arhiva de trimis. Completați întâi grupa și numele în variabila `ARCHIVE`, de
  exemplu `ARCHIVE=311CA_Popescu_Ion_Tema2.zip`. `make pack` se oprește, fără să creeze o arhivă, dacă
  lipsește `README`, dacă nu există surse `.c` sau dacă `ARCHIVE` are încă numele de exemplu.

```shell
$ make pack
rm -f 311CA_Popescu_Ion_Tema2.zip
zip -r 311CA_Popescu_Ion_Tema2.zip README Makefile commands.c library.c main.c commands.h library.h
```

`make pack` folosește programul `zip`; dacă lipsește, îl instalați cu `sudo apt install zip`. Arhiva
se trimite pe curs.upb.ro (enunțul, capitolul „Regulament”).

## Verdictele checkerului

- `OK`: programul s-a terminat cu codul 0, ieșirea și fișierele scrise sunt cele așteptate, iar
  Valgrind nu a găsit nimic.
- `WA` (Wrong Answer): programul s-a terminat normal, dar ieșirea sau un fișier scris diferă de cel
  așteptat.
- `UPS`: programul s-a oprit cu un cod diferit de 0 (de exemplu, acces invalid la memorie).
- `TLE` (Time Limit Exceeded): testul a depășit 5 secunde (180 de secunde sub Valgrind).
- Peste 128 MB de memorie, `malloc` întoarce `NULL`: programul se oprește de obicei cu `UPS` (sau
  primește `WA`), pentru că checkerul nu are un verdict separat pentru memorie.
- `MEM_UPS`: Valgrind a găsit memorie neeliberată sau un acces invalid. Testul nu primește puncte.

Verificatorul aplică și trei reguli ale temei (enunțul, „Obiectivele temei” și M8):

- **alocarea dinamică**: o soluție care ține datele în tablouri de dimensiune fixă în loc de heap
  primește la fiecare test trecut 4/9 din punctaj, deci cel mult 40 din cele 90 de puncte ale
  checkerului (stilul urmează punctajul pe teste). Testul rămâne `OK`, cu avertismentul
  `warning: no dynamic allocation (...)`, care spune motivul:
  - secțiunile `.data` și `.bss` ale lui `./matrioska` (variabilele globale și `static`) depășesc 64 KiB;
  - testul nu mai trece când rulează a doua oară cu stiva limitată la 1 MiB (tablouri locale mari);
  - `./matrioska` nu apelează niciodată `malloc`, `calloc` sau `realloc`;
- **accesul direct**: un test care folosește `PEEK` rulează a doua oară, cu fiecare fișier `.mtr`
  complet extins cu octeți nuli până la 2 000 000 000 de octeți (un fișier rar, care nu ocupă loc pe
  disc). Răspunsul trebuie să fie același; un `PEEK` care încarcă tot fișierul depășește 128 MB.
  Toate celelalte teste fac aceeași verificare pe testul 23 (o singură dată pentru un executabil).
  Dacă `PEEK` încarcă tot fișierul, fiecare test trecut primește 11/16 din punctaj, deci cel mult
  61.875 din cele 90 de puncte ale checkerului. Testul rămâne `OK`, cu avertismentul
  `warning: PEEK loads the whole file (...)`. Dacă se aplică ambele limitări, ele se înmulțesc;
- **structurile**: testul 00 afișează un avertisment, fără depunctare, dacă sursele nu definesc nicio
  structură.

La stil, checkerul rulează `checkpatch` (vedeți tutorialul de coding style de pe OCW) și acordă până la
10 puncte, proporțional cu punctajul pe teste, doar dacă nu găsește probleme. Se scad câte 5 puncte
dacă `make build`, rulat cu Makefile-ul vostru, scrie ceva la ieșirea de eroare (de exemplu
warninguri) și pentru README lipsă sau sub 64 de octeți. Makefile-ul trebuie să compileze cu
`-Wall -Wextra` (ca `Makefile.example`); asta se verifică la corectarea manuală.

## Fișierele unui test

Fiecare test are directorul `tasks/matrioska/tests/NN-matrioska/`:

| Fișier | Conținut |
|---|---|
| `NN-matrioska.in` | comenzile testului (intrarea standard) |
| `NN-matrioska.ref` | ieșirea așteptată |
| `NN-matrioska.out` | ieșirea programului vostru, după rulare |
| `NN-matrioska.error` | ce a scris programul la ieșirea de eroare |
| `ref/` | fișierele `.mtr` și `.mtw` așteptate, dacă testul scrie fișiere |
| `env/in/` | fișierele de intrare ale testului (de exemplu bibliotecile pentru `LOAD` și `PEEK`) |
| `env/out/` | directorul de lucru al programului, cu fișierele scrise de el |
| `NN-matrioska.result.json` | verdictul: prima linie sau primul octet diferit |
| `NN-matrioska.valgrind` | raportul Valgrind, dacă a rulat |

Un test se poate rula și de mână. Fișierele numite în comenzi (`LOAD`, `PEEK`, `SAVE`) se caută în
directorul curent, deci rulați dintr-o copie a lui `env/in/` (checkerul face la fel, în `env/out/`):

```shell
root=$(pwd); t=tasks/matrioska/tests/23-matrioska
rm -rf /tmp/t23 && cp -r $t/env/in /tmp/t23        # o copie, ca SAVE să nu modifice testul
cd /tmp/t23 && "$root/matrioska" < "$root/$t/23-matrioska.in"; cd "$root"
```

Pentru depanare, vedeți tutorialele de pe OCW:
[Debugging](https://ocw.cs.pub.ro/courses/programare/debugging),
[Coding style](https://ocw.cs.pub.ro/courses/programare/coding-style).
