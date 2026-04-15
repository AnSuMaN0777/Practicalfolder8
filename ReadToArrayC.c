/* ReadToArrayC.c
   Practical 8, Part 1 (c)
   Reading file data into an array
   Author: Ansuman Thapa */

#include <stdio.h>

#define MAX_SIZE 100

int main() {
    int scores[MAX_SIZE];
    int count = 0;

    // Open numbers.txt
    FILE *fp = fopen("C:/Users/anita/Desktop/TBC/Assignment 4th SEM/Programing for cybersecurity/Practicalfolder8/numbers.txt", "r");

    if (fp == NULL) {
        printf("Error: Cannot open file\n");
        return 1;
    }

    printf("Reading data into array...\n");

    int value;

    while (count < MAX_SIZE && fscanf(fp, "%d", &value) == 1) {
        scores[count] = value;
        count++;
    }

    fclose(fp);

    printf("Successfully read %d values\n\n", count);

    printf("Array contents:\n");
    for (int i = 0; i < count; i++) {
        printf("scores[%d] = %d\n", i, scores[i]);
    }

    if (count > 0) {
        int max = scores[0];

        for (int i = 1; i < count; i++) {
            if (scores[i] > max) {
                max = scores[i];
            }
        }

        printf("\nMaximum value: %d\n", max);
    }

    return 0;
}
