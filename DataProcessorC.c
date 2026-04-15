/* DataProcessorC.c
   Practical 8, Part 2 (c)
   Complete file processing system
   Author: Ansuman Thapa */

#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 100

int readFile(const char *filename, int data[], int maxSize) {
    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        return -1;
    }

    int count = 0;
    int value;

    while (count < maxSize && fscanf(fp, "%d", &value) == 1) {
        data[count++] = value;
    }

    fclose(fp);
    return count;
}

bool writeResults(const char *filename, int data[], int size) {
    if (data == NULL || size <= 0) {
        return false;
    }

    FILE *fp = fopen(filename, "w");

    if (fp == NULL) {
        return false;
    }

    int sum = 0;
    int max = data[0];
    int min = data[0];

    for (int i = 0; i < size; i++) {
        sum += data[i];
        if (data[i] > max) max = data[i];
        if (data[i] < min) min = data[i];
    }

    float average = (float)sum / size;

    fprintf(fp, "========================================\n");
    fprintf(fp, "          DATA ANALYSIS REPORT\n");
    fprintf(fp, "========================================\n\n");
    fprintf(fp, "Summary Statistics:\n");
    fprintf(fp, "-------------------\n");
    fprintf(fp, "Total Values: %d\n", size);
    fprintf(fp, "Sum: %d\n", sum);
    fprintf(fp, "Average: %.2f\n", average);
    fprintf(fp, "Maximum: %d\n", max);
    fprintf(fp, "Minimum: %d\n\n", min);

    fprintf(fp, "Individual Values:\n");
    fprintf(fp, "-------------------\n");
    for (int i = 0; i < size; i++) {
        fprintf(fp, "Value %d: %d\n", i + 1, data[i]);
    }

    fprintf(fp, "\n========================================\n");

    fclose(fp);
    return true;
}

int main() {
    int data[MAX_SIZE];

    printf("========================================\n");
    printf("       DATA PROCESSING SYSTEM\n");
    printf("========================================\n\n");

    printf("Reading data from 'numbers.txt'...\n");
    int count = readFile(
        "C:/Users/anita/Desktop/TBC/Assignment 4th SEM/Programing for cybersecurity/Practicalfolder8/numbers.txt",
        data,
        MAX_SIZE
    );

    if (count == -1) {
        printf("Error: Cannot open input file\n");
        return 1;
    }

    if (count == 0) {
        printf("Error: No data in input file\n");
        return 1;
    }

    printf("Successfully read %d values\n\n", count);

    printf("Generating report...\n");
    if (!writeResults(
            "C:/Users/anita/Desktop/TBC/Assignment 4th SEM/Programing for cybersecurity/Practicalfolder8/analysis_report.txt",
            data,
            count)) {
        printf("Error: Cannot write output file\n");
        return 1;
    }

    printf("Report written to 'analysis_report.txt'\n\n");
    printf("========================================\n");
    printf("Processing completed successfully!\n");
    printf("========================================\n");

    return 0;
}
