# Copyright PCLP Team, 2026
# Example Makefile for the Matrioska homework: `make build` must produce ./matrioska.

CC=gcc
CFLAGS=-g -Wall -Wextra -std=c99 -Iinclude #Iinclude to look in the /include dir for .h

SRC= $(wildcard src/*/*.c src/*.c) #to look in src/ but also in subdir of src 
HDR= $(wildcard include/*.h)

build: matrioska

matrioska: $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) -o matrioska

# Submission archive, named as in the course rules: Grupa_Nume_Prenume_Tema2.zip.
# Put your group and name here, e.g. ARCHIVE=311CA_Popescu_Ion_Tema2.zip
ARCHIVE=Grupa_Nume_Prenume_Tema2.zip

# `make pack` stops, without creating anything, if a required file is missing or ARCHIVE still
# holds the placeholder name.
pack:
	@test -f README || { echo "make pack: lipsește fișierul README"; exit 1; }
	@test -f Makefile || { echo "make pack: lipsește fișierul Makefile"; exit 1; }
	@test -n "$(wildcard *.c)" || { echo "make pack: nu există surse .c"; exit 1; }
	@test "$(ARCHIVE)" != "Grupa_Nume_Prenume_Tema2.zip" || { echo "make pack: completați grupa și numele în ARCHIVE"; exit 1; }
	rm -f $(ARCHIVE)
	zip -r $(ARCHIVE) README Makefile $(wildcard *.c) $(wildcard *.h)

clean:
	rm -f matrioska

.PHONY: build pack clean
