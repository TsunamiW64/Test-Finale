/*
 * COMMIT 1 — Importazione dati e parsing CSV
 *
 * In questo primo passo implementiamo:
 * - apertura del file CSV
 * - salto delle righe di metadati (#group, #datatype, #default)
 * - lettura delle righe successive
 * - suddivisione della riga in colonne tramite strtok_r
 * - stampa di debug per verificare che il parsing funzioni
 *
 * NON facciamo ancora alcuna elaborazione matematica.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_LEN 2048
#define MAX_COLS 64

int main() {

    // Percorso del file CSV
    FILE *fp = fopen("C:/Users/Esame/testfinale", "r"); 
    if (!fp) {
        perror("Errore apertura file");
        return 1;
    }

    char line[LINE_LEN];

    // --- 1) SALTA LE RIGHE DI METADATI ---
    do {
        if (!fgets(line, LINE_LEN, fp)) {
            printf("File vuoto o non valido.\n");
            return 1;
        }
    } while (line[0] == '#');

    // --- 2) SALTIAMO L'HEADER ---
    // La riga letta sopra è l'header, quindi non la usiamo.

    // --- 3) LEGGIAMO LE RIGHE DI DATI ---
    while (fgets(line, LINE_LEN, fp)) {

        if (line[0] == '#') continue; // sicurezza

        char *cols[MAX_COLS];
        int col = 0;
        char *rest = line;
        char *token;

        // Split della riga
        while ((token = strtok_r(rest, ",\n\r", &rest)) && col < MAX_COLS) {
            cols[col++] = token;
        }

        // Stampa di debug: mostra quante colonne ha la riga
        printf("Riga con %d colonne: %s\n", col, line);
    }

    fclose(fp);
    return 0;
}