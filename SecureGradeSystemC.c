/* SecureGradeSystemC.c
   Practical 8, Part 3 (c)
   Complete Secure Grade Management System
   Author: Ansuman Thapa */

#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 100
#define MIN_GRADE 0
#define MAX_GRADE 100

char getLetterGrade(int mark) {
    if (mark >= 90) {
        return 'A';
    } else if (mark >= 80) {
        return 'B';
    } else if (mark >= 70) {
        return 'C';
    } else if (mark >= 60) {
        return 'D';
    } else {
        return 'F';
    }
}

bool readGrades(const char *filename, int grades[], int *count, int maxSize) {
    if (filename == NULL || grades == NULL || count == NULL) {
        printf("Error: NULL parameter detected\n");
        return false;
    }

    if (maxSize <= 0 || maxSize > MAX_SIZE) {
        printf("Error: Invalid max size\n");
        return false;
    }

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Cannot open file '%s'\n", filename);
        return false;
    }

    *count = 0;
    int value;
    int invalidCount = 0;

    while (*count < maxSize && fscanf(fp, "%d", &value) == 1) {
        if (value < MIN_GRADE || value > MAX_GRADE) {
            printf("Warning: Invalid grade %d rejected\n", value);
            invalidCount++;
            continue;
        }

        grades[*count] = value;
        (*count)++;
    }

    fclose(fp);

    if (*count == 0) {
        printf("Error: No valid grades found\n");
        return false;
    }

    printf("Valid grades accepted: %d\n", *count);
    printf("Invalid grades rejected: %d\n", invalidCount);

    return true;
}

void calculateStatistics(const int grades[], int size, int *sum,
                         float *average, int *highest, int *lowest) {
    if (grades == NULL || sum == NULL || average == NULL || highest == NULL || lowest == NULL || size <= 0) {
        return;
    }

    *sum = 0;
    *highest = grades[0];
    *lowest = grades[0];

    for (int i = 0; i < size; i++) {
        *sum += grades[i];

        if (grades[i] > *highest) {
            *highest = grades[i];
        }

        if (grades[i] < *lowest) {
            *lowest = grades[i];
        }
    }

    *average = (float)(*sum) / size;
}

bool writeReport(const char *filename, const int grades[], int size,
                 int sum, float average, int highest, int lowest) {
    if (filename == NULL || grades == NULL || size <= 0) {
        printf("Error: Invalid parameters for report writing\n");
        return false;
    }

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: Cannot create report file '%s'\n", filename);
        return false;
    }

    if (fprintf(fp, "========================================\n") < 0) {
        fclose(fp);
        return false;
    }

    fprintf(fp, "              GRADE REPORT\n");
    fprintf(fp, "========================================\n\n");

    fprintf(fp, "Summary Statistics:\n");
    fprintf(fp, "-------------------\n");
    fprintf(fp, "Total Students: %d\n", size);
    fprintf(fp, "Total Score: %d\n", sum);
    fprintf(fp, "Average Score: %.2f\n", average);
    fprintf(fp, "Highest Score: %d\n", highest);
    fprintf(fp, "Lowest Score: %d\n\n", lowest);

    fprintf(fp, "Individual Grades:\n");
    fprintf(fp, "-------------------\n");

    for (int i = 0; i < size; i++) {
        fprintf(fp, "Student %d: %d (%c)\n", i + 1, grades[i], getLetterGrade(grades[i]));
    }

    fprintf(fp, "\n========================================\n");
    fprintf(fp, "End of Report\n");
    fprintf(fp, "========================================\n");

    fclose(fp);
    return true;
}

int main() {
    int grades[MAX_SIZE];
    int count;
    int sum, highest, lowest;
    float average;

    printf("========================================\n");
    printf("      SECURE GRADE MANAGEMENT SYSTEM\n");
    printf("========================================\n\n");

    if (!readGrades(
            "C:/Users/anita/Desktop/TBC/Assignment 4th SEM/Programing for cybersecurity/Practicalfolder8/grades_input.txt",
            grades,
            &count,
            MAX_SIZE)) {
        printf("Failed to read grades from file.\n");
        return 1;
    }

    calculateStatistics(grades, count, &sum, &average, &highest, &lowest);

    if (!writeReport(
            "C:/Users/anita/Desktop/TBC/Assignment 4th SEM/Programing for cybersecurity/Practicalfolder8/grades_report.txt",
            grades,
            count,
            sum,
            average,
            highest,
            lowest)) {
        printf("Failed to write report.\n");
        return 1;
    }

    printf("\nReport generated successfully!\n");
    printf("Check 'grades_report.txt' for the full report.\n");

    return 0;
}
