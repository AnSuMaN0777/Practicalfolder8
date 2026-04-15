/* WriteScoresB.c
   Practical 8, Part 1 (b)
   Basic file writing with error checking
   Author: Ansuman Thapa */

#include <stdio.h>

int main() {
    // Create or overwrite scores_output.txt
    FILE *fp = fopen("C:/Users/anita/Desktop/TBC/Assignment 4th SEM/Programing for cybersecurity/Practicalfolder8/scores_output.txt", "w");

    if (fp == NULL) {
        printf("Error: Cannot create file 'scores_output.txt'\n");
        return 1;
    }

    printf("Writing scores to file...\n");

    fprintf(fp, "Student Score Report\n");
    fprintf(fp, "====================\n\n");
    fprintf(fp, "Student 1: %d\n", 85);
    fprintf(fp, "Student 2: %d\n", 92);
    fprintf(fp, "Student 3: %d\n", 78);
    fprintf(fp, "Student 4: %d\n", 95);
    fprintf(fp, "Student 5: %d\n", 88);
    fprintf(fp, "\n====================\n");
    fprintf(fp, "Total Students: %d\n", 5);

    fclose(fp);

    printf("File 'scores_output.txt' created successfully!\n");
    printf("Open the file to see the contents.\n");

    return 0;
}
