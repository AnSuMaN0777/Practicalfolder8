/* FileReadFunctionA.c
   Practical 8, Part 2 (a)
   Modular file reading with functions
   Author: Ansuman Thapa */

#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 100

int readDataFromFile(const char *filename, int data[], int maxSize) {
    FILE *fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: Cannot open file '%s'\n", filename);
        return -1;
    }

    int count = 0;
    int value;

    while (count < maxSize && fscanf(fp, "%d", &value) == 1) {
        data[count] = value;
        count++;
    }

    fclose(fp);
    return count;
}

void displayArray(int data[], int size) {
    printf("Array contents (%d elements):\n", size);
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

int calculateSum(int data[], int size) {
    int sum = 0;

    for (int i = 0; i < size; i++) {
        sum += data[i];
    }

    return sum;
}

int main() {
    int numbers[MAX_SIZE];

    printf("Reading data from file using functions...\n\n");

    int count = readDataFromFile(
        "C:/Users/anita/Desktop/TBC/Assignment 4th SEM/Programing for cybersecurity/Practicalfolder8/numbers.txt",
        numbers,
        MAX_SIZE
    );

    if (count == -1) {
        printf("Failed to read data\n");
        return 1;
    }

    if (count == 0) {
        printf("Warning: No data read from file\n");
        return 1;
    }

    printf("Successfully read %d values\n\n", count);

    displayArray(numbers, count);

    int sum = calculateSum(numbers, count);
    printf("\nSum: %d\n", sum);
    printf("Average: %.2f\n", (float)sum / count);

    return 0;
}
