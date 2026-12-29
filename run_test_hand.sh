#!/bin/bash

# Verifică dacă ai dat numărul maxim n ca argument
if [ -z "$1" ]; then
    echo "Utilizare: $0 <numar_test_maxim>"
    echo "Exemplu:   $0 5   (ruleaza testele 00 .. 05)"
    exit 1
fi

MAX_TEST=$1
LINK_DIR="./link_tests"
EXEC="./matrioska"

# Creează symlink-ul dacă nu există deja
if [ ! -e "$LINK_DIR" ]; then
    ln -s ./tasks/matrioska/tests/ "$LINK_DIR"
fi

# Parcurge de la 0 la MAX_TEST
for (( i=0; i<=MAX_TEST; i++ )); do
    TEST_NUM=$(printf "%02d" "$i")
    TEST_DIR="$LINK_DIR/${TEST_NUM}-matrioska"
    IN_FILE="$TEST_DIR/${TEST_NUM}-matrioska.in"
    REF_FILE="$TEST_DIR/${TEST_NUM}-matrioska.ref"

    if [ ! -f "$IN_FILE" ] || [ ! -f "$REF_FILE" ]; then
        echo "[$TEST_NUM] Lipsesc fisierele de test ($TEST_DIR), sar peste..."
        continue
    fi

    echo "========================================"
    echo "Test $TEST_NUM"
    echo "========================================"

    # 1. Rulează programul și compară output-ul cu .ref folosind diff
    OUT_FILE=$(mktemp)
    "$EXEC" < "$IN_FILE" > "$OUT_FILE"

    if diff -u "$REF_FILE" "$OUT_FILE" > /dev/null; then
        echo "  Output:   PASS"
    else
        echo "  Output:   FAIL (diferente intre output si .ref):"
        diff -u "$REF_FILE" "$OUT_FILE" | head -n 30
    fi
    rm -f "$OUT_FILE"

    # 2. Rulează Valgrind (ascunde output-ul programului ca să vezi clar doar erorile/leak-urile)
    VG_OUT=$(mktemp)
    valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1 \
        "$EXEC" < "$IN_FILE" > /dev/null 2> "$VG_OUT"

    if [ $? -eq 0 ]; then
        echo "  Valgrind: PASS (0 errors, 0 leaks)"
    else
        echo "  Valgrind: FAIL"
        grep -E "Invalid|definitely lost|indirectly lost|possibly lost|ERROR SUMMARY" "$VG_OUT"
    fi
    rm -f "$VG_OUT"
done
