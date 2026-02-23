/*
 * COMMIT 2 — Elaborazione dati: media e deviazione standard
 *
 * In questo commit aggiungiamo:
 * - struttura SensorStats per memorizzare i dati aggregati
 * - ricerca del sensore tramite funzione find_sensor()
 * - accumulo di count, somma e somma dei quadrati
 * - calcolo della media e della deviazione standard
 *
 * Il parsing è ancora basato sul numero di colonne,
 * ma ora estraiamo _value e entity_id.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define LINE_LEN 2048
#define MAX_COLS 64
#define MAX_SENSORS 200
#define MAX_ID_LEN 64

typedef struct {
    char id[MAX_ID_LEN];
    int count;
    double sum;
    double sum_sq;
} SensorStats;

// Cerca un sensore già registrato
int find_sensor(SensorStats sensors[], int count, const char *id) {
    for (int i = 0; i < count; i++) {
        if (strcmp(sensors[i].id, id) == 0)
            return i;
    }
    return -1;
}

int main() {

    FILE *fp = fopen("C:/Users/Esame/testfinale", "r");
    if (!fp) {
        perror("Errore apertura file");
        return 1;
    }

    char line[LINE_LEN];
    SensorStats sensors[MAX_SENSORS];
    int sensor_count = 0;

    // Salta metadati
    do {
        if (!fgets(line, LINE_LEN, fp)) return 1;
    } while (line[0] == '#');

    // Salta header

    while (fgets(line, LINE_LEN, fp)) {

        if (line[0] == '#') continue;

        char *cols[MAX_COLS];
        int col = 0;
        char *rest = line;
        char *token;

        while ((token = strtok_r(rest, ",\n\r", &rest)) && col < MAX_COLS) {
            cols[col++] = token;
        }

        if (col < 6) continue;

        // entity_id = ultima colonna
        char *entity = cols[col - 1];

        // _value = quinta colonna dalla fine
        double value = atof(cols[col - 5]);

        int idx = find_sensor(sensors, sensor_count, entity);
        if (idx == -1) {
            idx = sensor_count++;
            strncpy(sensors[idx].id, entity, MAX_ID_LEN);
            sensors[idx].count = 0;
            sensors[idx].sum = 0;
            sensors[idx].sum_sq = 0;
        }

        sensors[idx].count++;
        sensors[idx].sum += value;
        sensors[idx].sum_sq += value * value;
    }

    fclose(fp);

    // --- CALCOLO STATISTICHE ---
    printf("Statistiche per sensore:\n");
    printf("%-30s %-10s %-15s %-15s\n", "Sensore", "N", "Media", "Dev.Std");

    for (int i = 0; i < sensor_count; i++) {
        double mean = sensors[i].sum / sensors[i].count;
        double variance = (sensors[i].sum_sq / sensors[i].count) - (mean * mean);
        double stddev = sqrt(variance);

        printf("%-30s %-10d %-15.4f %-15.4f\n",
               sensors[i].id, sensors[i].count, mean, stddev);
    }

    return 0;
}