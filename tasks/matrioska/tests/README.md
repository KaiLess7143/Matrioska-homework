# Testele temei Matrioșka

Cele 71 de teste sunt suita oficială: aceleași teste, cu același punctaj, rulează și pe vmchecker.

Testele rulează în ordinea de mai jos: întâi testele de pornire, apoi câte o comandă nouă (sau o variantă nouă a unei comenzi) pe test, apoi integrarea și cazurile-limită, apoi scara.
Fiecare test de nivel 1–2 folosește doar comenzile introduse înaintea lui; primul test care pică arată, de obicei, prima funcționalitate neterminată.

Un singur test, după `make build`:

```shell
python3 tasks/matrioska/run_test 05
```

Nota finală se stabilește pe vmchecker, iar stilul și README-ul se verifică și la corectarea manuală.

Primul test care pică, în ordinea suitei:

```shell
python3 tasks/matrioska/run_test --first-failure
```

Pentru fiecare test rămân, în `tasks/matrioska/tests/NN-matrioska/`: comenzile (`.in`), ieșirea așteptată (`.ref`), ieșirea programului (`.out`), fișierele așteptate (`ref/`), fișierele scrise de program (`env/out/`) și verdictul (`.result.json`).

| Nr. | Nivel | Milestone | Introduce | Obiectiv | Puncte | Calculabil de mână | Vizual |
|---:|---|---|---|---|---:|---|---|
| 00 | 1 | M1 | NEW | Prima comandă: NEW creează două definiții cu identificatorii 1 și 2 | 1 | da | nu |
| 01 | 1 | M1 | RECT | RECT adaugă dreptunghiuri și le numerotează de la 1 | 1 | da | nu |
| 02 | 1 | M1 | EXIT | EXIT oprește citirea: comanda de după EXIT nu se mai execută | 1 | da | nu |
| 03 | 2 | M1 | INFO | Primul INFO: cadrul, elementele și numărul de dreptunghiuri ale unei case | 1 | da | nu |
| 04 | 2 | M1 | WORLD | Primul WORLD: o lume fără repetare | 1 | da | nu |
| 05 | 2 | M1 | PROBE | Primul PROBE: culoarea unei celule și elementul care o dă; 0 în afara casei | 1 | da | nu |
| 06 | 2 | M1 | SHOW | Primul SHOW: o casă de 4×4 cu o fereastră transparentă | 1 | da | da |
| 07 | 2 | M2 | PLACE | Primul PLACE: o ușă plasată în colțul unei case | 1 | da | da |
| 08 | 2 | M2 | PLACE cu translație | PLACE cu translație: ușa mutată în (1, 1) | 1 | da | da |
| 09 | 2 | M2 | PLACE cu repetare finită | PLACE cu repetare: un gard de patru stâlpi, cu spații transparente | 1 | da | da |
| 10 | 2 | M2 | ierarhie pe mai multe niveluri | Ierarhie pe trei niveluri: ușă, casă, stradă | 1 | da | da |
| 11 | 2 | M3 | PLACE cu rotație | Prima rotație: litera L rotită cu 90° (exemplul din A.3) | 1 | da | da |
| 12 | 2 | M3 | PLACE cu oglindire | Prima oglindire: litera L oglindită stânga–dreapta (exemplul din A.3) | 1 | da | da |
| 13 | 2 | M4 | WORLD cu perioade (lume infinită) | Prima lume infinită: o dală de 2×2 repetată, văzută pe 6×4 celule | 1 | da | da |
| 14 | 2 | M4 | RENDER | Primul RENDER: o fereastră de 3×3 într-un fișier MTW1 de 45 de octeți | 1 | da | da |
| 15 | 2 | M4 | RENDER cu pas mai mare decât 1 | RENDER cu pas 2: din casa de 4×4 se iau doar celulele cu coordonate pare | 1 | da | da |
| 16 | 2 | M5 | ALIAS | Primul ALIAS: două nume, o singură modificare, vizibilă prin amândouă | 1 | da | nu |
| 17 | 2 | M5 | SHALLOW | Primul SHALLOW: lista copiei este nouă, ușa rămâne comună | 1 | da | da |
| 18 | 2 | M5 | DEEP | Primul DEEP: copia unei case mici nu se schimbă când se schimbă ușa originală | 1 | da | da |
| 19 | 2 | M5 | ERASE | Primul ERASE: elementul din mijloc dispare, cel de după coboară o poziție | 1 | da | nu |
| 20 | 2 | M6 | DROP | Primul DROP: In use, conținut încă partajat, conținut eliberat | 1 | da | nu |
| 21 | 2 | M7 | SAVE | Primul SAVE: o bibliotecă cu o singură definiție, 116 octeți | 1 | da | da |
| 22 | 2 | M7 | LOAD | Primul LOAD: un fișier mic, dat de test, nu scris de program | 1 | da | nu |
| 23 | 2 | M8 | PEEK | Primul PEEK: trei definiții citite direct dintr-un fișier mic (exemplul F.4) | 1 | da | nu |
| 24 | 3 | M1 | – | SHOW: ferestre, celule transparente, culori în baza 16 | 0.75 | da | da |
| 25 | 3 | M1 | – | Erori: comenzi invalide, nume, argumente, cadru și ordinea lor | 0.75 | da | da |
| 26 | 3 | M1 | – | Marginile cadrului (10^18), separatori, CRLF, numere afișate ca valori citite | 0.75 | nu | da |
| 27 | 3 | M2 | – | Invalid reference, Out of frame și Overlap with K | 0.89 | da | nu |
| 28 | 3 | M2 | – | Numărul de dreptunghiuri din desfacerea completă | 0.89 | nu | nu |
| 29 | 3 | M2 | – | Transparența copiilor și ordinea elementelor în părinte | 0.89 | da | da |
| 30 | 3 | M2 | – | Domeniul argumentelor lui PLACE și ordinea erorilor | 0.89 | da | nu |
| 31 | 3 | M2 | – | rects saturat la 10^18, inclusiv copii fără dreptunghiuri | 0.89 | nu | nu |
| 32 | 3 | M2 | – | Prioritatea elementelor: ultimul adăugat este deasupra | 0.89 | da | da |
| 33 | 3 | M3 | – | Rețele de copii orientate: pașii se raportează la cadrul orientat | 0.8 | da | da |
| 34 | 3 | M3 | – | Orientări compuse pe mai multe niveluri | 0.8 | nu | da |
| 35 | 3 | M3 | – | Erori dependente de cadrul orientat | 0.8 | da | nu |
| 36 | 3 | M3 | – | Toate cele opt orientări ale aceluiași motiv | 0.8 | da | da |
| 37 | 3 | M4 | – | Lume periodică: coordonate negative și indicii plăcii | 0.83 | da | da |
| 38 | 3 | M4 | – | RENDER cu pas 1: fereastra MTW1 a unei lumi ierarhice | 0.83 | nu | da |
| 39 | 3 | M4 | – | RENDER cu pas mare: imaginea micșorată a covorului | 0.83 | nu | da |
| 40 | 3 | M4 | – | Ordinea erorilor la RENDER și ferestre de 1024 de celule | 0.83 | da | da |
| 41 | 3 | M4 | – | Benzi transparente, axe independente, perioade invalide | 0.83 | da | da |
| 42 | 3 | M5 | – | ALIAS: aceeași listă de elemente sub două nume | 2 | da | da |
| 43 | 3 | M5 | – | ALIAS, SHALLOW și DEEP față în față (exemplul din D.4) | 2 | da | nu |
| 44 | 3 | M5 | – | DEEP păstrează partajarea internă: o componentă plasată de 41 de ori | 2 | nu | da |
| 45 | 3 | M5 | – | Cicluri prin alias, SHALLOW și DEEP: invariantul pe cid | 2 | da | nu |
| 46 | 3 | M5 | – | SHALLOW și ERASE împreună: liste independente, componente comune | 2 | da | da |
| 47 | 3 | M5 | – | DEEP: aliasuri în ierarhie, conflicte de nume, atomicitate | 2 | da | da |
| 48 | 3 | M6 | – | DROP: referințe, rădăcina lumii, aliasuri, identificatori nerefolosiți | 1.25 | da | nu |
| 49 | 3 | M6 | – | Ștergeri posibile doar după ERASE; cid-ul rămâne după fondator | 1.25 | da | nu |
| 50 | 3 | M7 | – | SAVE: formatul MTR2 octet cu octet (exemplul din F.4) | 1.67 | da | da |
| 51 | 3 | M7 | – | SAVE, LOAD, SAVE: fișiere identice, aliasuri păstrate, next_id continuă | 1.67 | nu | da |
| 52 | 3 | M7 | – | LOAD atomic: fișiere trunchiate, semnătură greșită, fișier lipsă | 1.67 | da | nu |
| 53 | 3 | M7 | – | Bibliotecă goală, LOAD care înlocuiește tot și LOAD eșuat | 1.67 | da | da |
| 54 | 3 | M8 | – | PEEK reușește pe un fișier trunchiat dacă înregistrările necesare sunt întregi | 1 | da | nu |
| 55 | 3 | M8 | – | PEEK: fișier lipsă, antet trunchiat, semnătură greșită, identificatori absenți | 1 | da | nu |
| 56 | 3 | M8 | – | PEEK numește copiii prin index: aliasuri, fondator șters, copii profunde | 1 | da | nu |
| 57 | 3 | M8 | – | PEEK nu modifică biblioteca din memorie | 1 | da | nu |
| 58 | 4 | M1 | – | 2000 de definiții: căutarea numelor, creșterea tablourilor, identificatori | 0.75 | nu | nu |
| 59 | 4 | M2 | – | Ierarhie cu 61 de niveluri: drum lung în PROBE | 0.89 | nu | da |
| 60 | 4 | M2 | – | 1500 de plasări într-un conținut: verificarea amprentelor | 0.89 | nu | da |
| 61 | 4 | M2 | – | Covorul de 37 de niveluri și o rețea de 10^18 copii: evaluare fără desfacere | 0.88 | nu | da |
| 62 | 4 | M3 | – | Orientări pe cadre de 10^17: fără depășire în w−1−u | 0.8 | nu | nu |
| 63 | 4 | M4 | – | Coordonate de ±10^18 și un covor periodic departe de origine | 0.85 | nu | da |
| 64 | 4 | M5 | – | Mii de adăugări printr-un alias, citite prin celălalt nume | 2 | nu | da |
| 65 | 4 | M5 | – | DEEP peste 61 de niveluri cu aliasuri și DEEP al unei copii profunde | 2 | nu | da |
| 66 | 4 | M6 | – | 100 de aliasuri ale unui conținut de 4000 de elemente | 1.25 | nu | nu |
| 67 | 4 | M6 | – | Mii de creări și ștergeri: memorie eliberată exact o dată (decis de valgrind) | 1.25 | nu | nu |
| 68 | 4 | M7 | – | LOAD atomic al unei biblioteci de 199 501 elemente, peste una la fel de mare | 1.67 | nu | da |
| 69 | 4 | M7 | – | SAVE și LOAD repetate; toate câmpurile MTR2 cu valori mari | 1.65 | nu | da |
| 70 | 4 | M8 | – | PEEK repetat pe un fișier cu 40 de definiții și 3940 de elemente | 1 | nu | nu |
