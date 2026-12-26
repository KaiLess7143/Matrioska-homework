# MATRIOȘKA Studio

Studio vă arată ce a produs programul vostru la testele temei: ieșirea standard comparată cu
referința, ferestrele `SHOW` și `MTW1` desenate una lângă alta, bibliotecile `MTR2` octet cu octet,
verdictele checkerului și rapoartele Valgrind, alături de rezultatele așteptate ale testelor.

Studio nu dă note. Nota o calculează checkerul, pe vmchecker, cu aceleași 71 de teste pe care le
aveți local. Studio nu calculează rezultatul corect în locul programului vostru; afișează doar fișierele
pe care le-au scris programul și checkerul.

## Pornire, pe mașina virtuală sau pe Linux

În directorul checkerului:

```
make build
./check
./studio
```

`./studio` afișează o adresă de forma `http://127.0.0.1:8765/` și încearcă să deschidă browserul.
Dacă browserul nu se deschide, copiați adresa în el. Opriți Studio cu Ctrl+C.

Puteți rula și câte un test, din terminal sau din Studio (butonul „Rulează testul”):

```
python3 tasks/matrioska/run_test 05
python3 tasks/matrioska/run_test 05 --valgrind
python3 tasks/matrioska/run_test --first-failure
```

După o rulare din terminal, apăsați „Reîncarcă” în Studio.

## Fără interfață grafică: SSH, WSL, server

```
./studio --no-browser
```

- **WSL2:** deschideți adresa afișată în browserul din Windows; `127.0.0.1` funcționează direct.
- **SSH:** pe calculatorul vostru rulați `ssh -L 8765:127.0.0.1:8765 utilizator@mașina`, apoi
  deschideți `http://127.0.0.1:8765/` local.
- **Mașină virtuală cu browser în gazdă:** folosiți redirecționarea de porturi a mașinii virtuale
  (portul 8765 al oaspetelui către portul 8765 al gazdei) sau SSH, ca mai sus.

Alt port: `./studio --port 9000`. Opțiunea `--host` face Studio vizibil în rețea; nu o folosiți
decât dacă știți de ce aveți nevoie de ea.

## Rezultate de pe altă mașină

Dacă nu puteți deschide un browser lângă mașina pe care rulați checkerul, creați acolo o arhivă:

```
./studio export
```

Se creează `matrioska-results.zip`, cu testele și rezultatele programului vostru:
ieșirile, verdictele, rapoartele Valgrind și fișierele `.mtr` / `.mtw`. Arhiva nu conține codul
sursă, executabilul sau alte fișiere de pe disc. Copiați arhiva pe calculatorul vostru, porniți
acolo Studio (`./studio`, din arhiva checkerului; are nevoie doar de Python 3) și trageți arhiva în
pagină. Fișierele se citesc doar în browserul vostru; nu se încarcă pe niciun server.

Puteți deschide și fișiere `.mtr` sau `.mtw` separate, fără arhivă.

## Ce găsiți în Studio

- **Progres:** testele care trec, pică sau nu au fost rulate, pe milestone-uri și niveluri; primul test
  care pică și comanda pe care o introduce. Un test trecut de o soluție fără alocare dinamică apare
  cu motivul și se punctează cu 4/9, iar unul al cărui `PEEK` încarcă tot fișierul, cu 11/16, ca în
  checker (vedeți `README-checker.md`).
- **Visual Checker:** pentru fiecare test, comenzile, ieșirea așteptată față de cea obținută,
  ferestrele așteptate, obținute și diferențele lor, fișierele binare și raportul Valgrind.
  Tastele `n` și `p` trec la testul următor sau anterior care pică.
- **World Explorer:** ferestrele calculate de programul vostru, la coordonatele lor din lume.
  Zonele hașurate nu au fost calculate. Arată și ierarhia unei biblioteci `MTR2`.
- **Memory Inspector:** cine partajează ce conținut, cine plasează pe cine, și ce s-a schimbat
  între două biblioteci salvate (ALIAS, SHALLOW, DEEP). Este o interpretare a fișierelor, nu
  adrese de memorie; erorile de memorie reale le arată Valgrind.
- **Binary Inspector:** octeții unui fișier `MTR2` sau `MTW1`, câmpul din specificație căruia îi
  aparține fiecare octet și, între două fișiere, primul octet diferit.

## Încă nu aveți rezultate?

Studio arată doar ce a produs programul vostru. Până la primul test rulat, pagina vă arată pașii:

1. `make build`;
2. `python3 tasks/matrioska/run_test 00` (primul test) sau `./check` (toate);
3. ferestrele `MTW1` apar după primul test cu `RENDER` (testul 14), bibliotecile `MTR2` după primul
   test cu `SAVE` (testul 21);
4. „Reîncarcă” în Studio.

## Probleme frecvente

- „Nu există ./matrioska”: rulați `make build`.
- Un test apare „de rulat din nou”: ieșirea s-a schimbat după ultima verificare. Rulați testul.
- „Portul 8765 este ocupat”: Studio încearcă automat următoarele porturi; altfel folosiți `--port`.
- Studio cere doar Python 3, fără alte pachete, fără internet și fără drepturi de administrator.
