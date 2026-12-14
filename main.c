#include "helpers.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void readLine(char *text, int size)
{
    if (fgets(text, size, stdin) != NULL) {
        char *newline = strchr(text, '\n');
        if (newline != NULL) {
            *newline = '\0';
        }
    }
}

// Written without AI
int main(void)
{
    // Declare the array to hold the run data, the time sorted array, the count, capacity, the filename input variable, user choice variable, 
    //     declare the averages (averageTime, averageDistance, averagePace, and slope) and their pointer variables.
    // Prompt the user for the input file name.
    // Load the saved data from the users input file into the run data array.
    // Repeat the until the user enters 0 (Quit):
    //      Show the user their list of choices
    //      Read the users choice from input
    //      If the user enters '1', read a time (in seconds), a distance (in miles), a pre-run meal, and the date the run took place
    //      If the user enters '2', calulate and print the progress report
    //      If the user enters '0', exit the loop
    //      If the user enters an invalid input, print "Invalid Input" and continue to the next cycle of the loop
    // Save all enties that exist in the run data array to the users input file
    // close the the user's input file
    // clear all arrays (runs, and timeSorted)
    // return 0

    int count = 0;
    int capacity = 0;

    Run *runs = NULL;
    Run *timeSorted = NULL;

    char filename[24];
    int userChoice = 1;

    double averageDistanceValue = 0.0;
    double averageTimeValue = 0.0;
    double averagePaceValue = 0.0;
    double slopeValue = 0.0;

    double *averageDistance = &averageDistanceValue;
    double *averageTime = &averageTimeValue;
    double *averagePace = &averagePaceValue;
    double *slope = &slopeValue;

    printf("Enter the file you would like to read run data from: ");
    readLine(filename, sizeof(filename));

    if (loadRuns(&runs, &count, &capacity, filename) == 0) {
        printf("Couldn't open file.\n");
    } else {
        printf("File loaded successfully.\n");
    }

    printf("Size of one record: %zu bytes\n", sizeof(Run));
    printf("Address of local variable: %p\n", (void *)&count);
    printf("Address of record 0: %p\n", (void *)&runs[0]);

    //WRITTEN WITHOUT AI
    while (userChoice != 0) {
        printf("- Enter 1 to add a new run.\n");
        printf("- Enter 2 for progress report.\n");
        printf("- Enter 0 to exit the program.\n");

        printf("Enter your choice: ");

        if (scanf("%d", &userChoice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');

            userChoice = -1;
        }

        if (userChoice == 1) {
            addRun(&runs, &count, &capacity);
        } else if (userChoice == 2) {

            if (count > 0){
                timeSorted = malloc((size_t)count * sizeof(Run));

                if (timeSorted != NULL){
                    sortByTime(runs, timeSorted, count);
                    calculateStats(runs, count, averageTime, averageDistance, averagePace, slope);
                    displayReport(count, averageTime, averageDistance, averagePace, slope, timeSorted);
                } else {
                    printf("Memory allocation failed.\n");
                    free(runs);
                    return 1;
                }
            } else {
                printf("No run data.\n");
            }

            free(timeSorted);
            timeSorted = NULL;
        } else if (userChoice != 0) {
            printf("Invalid Input. Please enter 0, 1, or 2.\n");
        }
    }

    if (saveRuns(runs, count, filename) == 1) {
        printf("Run data uploaded successfully\n");
    } else {
        printf("Error saving run data to file.\n");
    }

    free(runs);

    return 0;
}
