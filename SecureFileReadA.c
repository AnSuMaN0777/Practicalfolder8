/* SecureFileReadA.c
   Practical 8, Part 3 (a)
   Secure file reading with comprehensive validation
   Author: Ansuman Thapa */

#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 100
#define MIN_VALID 0
#define MAX_VALID 1000

bool readValidatedData(const char *filename, int data[], int *count, int maxSize) {
    if (filename == NULL || data == NULL || count == NULL) {
        printf("Error: NULL parameter detected\n");
        return false;
    }

    if (maxSize <= 0 || maxSize > MAX_SIZE) {
        printf("Error: Invalid maxSize parameter\n");
        return false;
    }

    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: Cannot open file '%s'\n", filename);
        return false;
    }

    *count = 0;
    int value;
    int rejectedCount = 0;

    printf("Reading and validating data from '%s'...\n", filename);
    printf("Valid range: %d to %d\n\n", MIN_VALID, MAX_VALID);

    while (*count < maxSize && fscanf(fp, "%d", &value) == 1) {
        if (value < MIN_VALID || value > MAX_VALID) {
            printf("WARNING: Invalid value %d (out of range) - REJECTED\n", value);
            rejectedCount++;
            continue;
        }

        printf("Valid: %d\n", value);
        data[*count] = value;
        (*count)++;
    }

    fclose(fp);

    printf("\n=================================\n");
    printf("Valid values accepted: %d\n", *count);
    printf("Invalid values rejected: %d\n", rejectedCount);
    printf("=================================\n\n");

    if (*count == 0) {
        printf("ERROR: No valid data was read\n");
        return false;
    }

    return true;
}

void displayArray(const int data[], int size) {
    printf("Array contents:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n\n");
}

int main() {
    int data[MAX_SIZE];
    int count;

    printf("========================================\n");
    printf("   SECURE FILE READING WITH VALIDATION\n");
    printf("========================================\n\n");

    if (readValidatedData(
            "C:/Users/anita/Desktop/TBC/Assignment 4th SEM/Programing for cybersecurity/Practicalfolder8/mixed_data.txt",
            data,
            &count,
            MAX_SIZE)) {
        printf("Successfully read %d valid values\n\n", count);
        displayArray(data, count);
    } else {
        printf("Failed to read valid data\n");
        return 1;
    }

    return 0;
}
