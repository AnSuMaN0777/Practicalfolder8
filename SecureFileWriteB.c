/* SecureFileWriteB.c
   Practical 8, Part 3 (b)
   Secure file writing with comprehensive error checking
   Author: Ansuman Thapa */

#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 100
#define MIN_SCORE 0
#define MAX_SCORE 100

bool writeValidatedData(const char *filename, const int data[], int size) {
    if (filename == NULL || data == NULL) {
        printf("Error: NULL parameter\n");
        return false;
    }

    if (size <= 0 || size > MAX_SIZE) {
        printf("Error: Invalid size %d\n", size);
        return false;
    }

    FILE *fp = fopen(filename, "w");

    if (fp == NULL) {
        printf("Error: Cannot create file '%s'\n", filename);
        return false;
    }

    printf("Writing validated data to '%s'...\n", filename);

    if (fprintf(fp, "Score Report\n") < 0) {
        printf("Error: Write operation failed\n");
        fclose(fp);
        return false;
    }

    fprintf(fp, "=============\n");
    fprintf(fp, "Total Entries: %d\n\n", size);

    int validCount = 0;
    int invalidCount = 0;

    for (int i = 0; i < size; i++) {
        if (data[i] < MIN_SCORE || data[i] > MAX_SCORE) {
            printf("WARNING: Score %d at index %d is invalid - SKIPPED\n", data[i], i);
            invalidCount++;
            continue;
        }

        if (fprintf(fp, "Score %d: %d\n", validCount + 1, data[i]) < 0) {
            printf("Error: Write failed at index %d\n", i);
            fclose(fp);
            return false;
        }

        validCount++;
    }

    fprintf(fp, "\n=============\n");
    fprintf(fp, "Valid scores written: %d\n", validCount);
    fprintf(fp, "Invalid scores skipped: %d\n", invalidCount);

    fclose(fp);

    printf("\n=================================\n");
    printf("Valid scores written: %d\n", validCount);
    printf("Invalid scores skipped: %d\n", invalidCount);
    printf("=================================\n");

    return true;
}

int main() {
    int scores[] = {85, 92, 150, 78, 95, -5, 88, 73, 200, 90};
    int count = 10;

    printf("========================================\n");
    printf("  SECURE FILE WRITING WITH VALIDATION\n");
    printf("========================================\n\n");

    printf("Original data:\n");
    for (int i = 0; i < count; i++) {
        printf("%d ", scores[i]);
    }
    printf("\n\n");

    printf("Valid range: %d to %d\n\n", MIN_SCORE, MAX_SCORE);

    if (writeValidatedData(
            "C:/Users/anita/Desktop/TBC/Assignment 4th SEM/Programing for cybersecurity/Practicalfolder8/validated_scores.txt",
            scores,
            count)) {
        printf("\nFile written successfully!\n");
        printf("Check 'validated_scores.txt' for results.\n");
    } else {
        printf("\nFailed to write file\n");
        return 1;
    }

    return 0;
}
