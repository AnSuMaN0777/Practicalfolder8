/* FileWriteFunctionB.c
   Practical 8, Part 2 (b)
   Modular file writing with functions
   Author: Ansuman Thapa */

#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 100

bool writeDataToFile(const char *filename, int data[], int size) {
    if (data == NULL || size <= 0) {
        printf("Error: Invalid parameters\n");
        return false;
    }

    FILE *fp = fopen(filename, "w");

    if (fp == NULL) {
        printf("Error: Cannot create file '%s'\n", filename);
        return false;
    }

    fprintf(fp, "Data Report\n");
    fprintf(fp, "===========\n");
    fprintf(fp, "Total Values: %d\n\n", size);

    for (int i = 0; i < size; i++) {
        fprintf(fp, "Value %d: %d\n", i + 1, data[i]);
    }

    fclose(fp);
    return true;
}

void processData(int data[], int size) {
    for (int i = 0; i < size; i++) {
        data[i] = data[i] * 2;
    }
}

int main() {
    int numbers[] = {10, 20, 30, 40, 50};
    int count = 5;

    printf("Original data:\n");
    for (int i = 0; i < count; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n\n");

    processData(numbers, count);

    printf("Processed data (doubled):\n");
    for (int i = 0; i < count; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n\n");

    if (writeDataToFile(
            "C:/Users/anita/Desktop/TBC/Assignment 4th SEM/Programing for cybersecurity/Practicalfolder8/processed_data.txt",
            numbers,
            count)) {
        printf("Data written to 'processed_data.txt' successfully!\n");
    } else {
        printf("Failed to write data\n");
        return 1;
    }

    return 0;
}
