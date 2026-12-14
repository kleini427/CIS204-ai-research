#include "helpers.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int loadRuns(Run **runs, int *count, int *capacity, const char *filename)
{
    /* Open the TSV file for reading. */
    /* Read each line and split it into date, time, distance, and meal fields. */
    /* Grow the dynamic array when needed using realloc to update the pointer. */
    /* Store valid records, update count and capacity, then close the file. */
    /* Return 1 on success or 0 if the file cannot be loaded. */

    FILE *file = fopen(filename, "r");
    char line[256];

    if (file == NULL) {
        printf("Error opening file for reading.\n");
        return 0;
    }

    *count = 0;

    if (*capacity == 0) {
        *capacity = 4;
        *runs = (Run *)malloc((size_t)*capacity * sizeof(Run));
        if (*runs == NULL) {
            *capacity = 0;
            fclose(file);
            printf("Memory allocation failed.\n"); // I added this error message. This is better than what the AI did because it informs the user about the specific issue encountered when trying to expand the runs array.
            return 0;
        }
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        Run run;

        if (strchr(line, '\t') != NULL) {
            if (sscanf(line, "%11[^\t]\t%d\t%lf\t%63[^\r\n]",
                       run.date, &run.time, &run.distance, run.meal) != 4) {
                continue;
            }
        } else {
            char *mealStart;
            char *dateStart;
            char *lineEnd;
            char *mealEnd;
            int position;

            if (sscanf(line, "%d %lf %n", &run.time, &run.distance,
                       &position) != 2) {
                continue;
            }

            mealStart = line + position;
            while (*mealStart == ' ' || *mealStart == '\t') {
                mealStart++;
            }

            lineEnd = line + strlen(line);
            while (lineEnd > mealStart &&
                   (lineEnd[-1] == '\r' || lineEnd[-1] == '\n' ||
                    lineEnd[-1] == ' ' || lineEnd[-1] == '\t')) {
                lineEnd--;
            }

            dateStart = lineEnd;
            while (dateStart > mealStart &&
                   dateStart[-1] != ' ' && dateStart[-1] != '\t') {
                dateStart--;
            }

            mealEnd = dateStart;
            while (mealEnd > mealStart &&
                   (mealEnd[-1] == ' ' || mealEnd[-1] == '\t')) {
                mealEnd--;
            }

            if (dateStart == lineEnd || mealStart == mealEnd) {
                continue;
            }

            if ((int)(lineEnd - dateStart) >= (int)sizeof(run.date) ||
                (int)(mealEnd - mealStart) >= (int)sizeof(run.meal)) {
                continue;
            }

            strncpy(run.date, dateStart, (size_t)(lineEnd - dateStart));
            run.date[lineEnd - dateStart] = '\0';

            strncpy(run.meal, mealStart, (size_t)(mealEnd - mealStart));
            run.meal[mealEnd - mealStart] = '\0';
        }

        if (run.time <= 0 || run.distance <= 0.0) {
            continue;
        }

        if (*count == *capacity) {
            Run *expanded;
            int newCapacity = *capacity * 2;

            expanded = (Run *)realloc(*runs,
                                      (size_t)newCapacity * sizeof(Run));
            if (expanded == NULL) {
                printf("Memory allocation failed.\n"); // I added this error message. This is better than what the AI did because it informs the user about the specific issue encountered when trying to load the runs.
                fclose(file);
                return 0;
            }

            *runs = expanded;
            *capacity = newCapacity;
        }

        (*runs)[*count] = run;
        (*count)++;
    }

    fclose(file);
    return 1;
}

void addRun(Run **runs, int *count, int *capacity)
{
    /* Prompt the user for date, run time, distance, and meal. */
    /* Validate inputs and reject values that cannot represent a valid run. */
    /* Grow the dynamic array when count has reached capacity. */
    /* Store the new run in the array and increase count. */

    Run run;
    int c;

    printf("Date (MM-DD-YYYY): ");
    if (scanf(" %11[^\n]", run.date) != 1) {
        printf("Invalid date input. Please follow the format (MM-DD-YYYY).\n");
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        return;
    }

    while ((c = getchar()) != '\n' && c != EOF) {
    }

    printf("Run time in seconds: ");
    if (scanf(" %d", &run.time) != 1 || run.time <= 0) {
        printf("Invalid input. Run time must be a numerical value that is greater than zero.\n");
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        return;
    }

    printf("Distance: ");
    if (scanf(" %lf", &run.distance) != 1 || !(run.distance > 0.0)) {
        printf("Invalid input. Distance must be a numerical value that is greater than zero.\n");
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        return;
    }

    while ((c = getchar()) != '\n' && c != EOF) {       
    }

    printf("Meal before run: ");
    if (fgets(run.meal, sizeof(run.meal), stdin) == NULL) {
        printf("Invalid meal input.\n");
        return;
    }

    run.meal[strcspn(run.meal, "\r\n")] = '\0';

    if (*count == *capacity) {
        Run *expanded;
        int newCapacity = (*capacity == 0) ? 4 : *capacity * 2;

        expanded = (Run *)realloc(*runs,
                                  (size_t)newCapacity * sizeof(Run));
        if (expanded == NULL) {
            printf("Unable to allocate memory for the new run.\n"); // I added this error message for clarity. This is better than what the AI did because it informs the user if there was an issue allocating memort to store the new run.
            return;
        }

        *runs = expanded;
        *capacity = newCapacity;
    }

    (*runs)[*count] = run;
    (*count)++;
    printf("Run added successfully.\n");
}

int saveRuns(const Run *runs, int count, const char *filename)
{
    /* Open the TSV file for writing. */
    /* Write each run in date, time, distance, meal order using tab separators. */
    /* Close the file and report whether the save completed successfully. */

    FILE *file = fopen(filename, "w");
    int i;

    if (file == NULL) {
        printf("Error opening file for writing.\n"); // I added this error message for clarity. This is better than what the AI did because it informs the user about the specific issue encountered when trying to save the runs.
        return 0;
    }

    for (i = 0; i < count; i++) {
        fprintf(file, "%s\t%d\t%.2f\t%s\n",
                runs[i].date, runs[i].time,
                runs[i].distance, runs[i].meal);
    }

    fclose(file);
    return 1;
}

void sortByTime(Run *runs, Run *timeSorted, int count)
{
    /* Compare pairs of runs by their time values. */
    /* Swap runs so the array is ordered from shortest to longest time. */

    int i;

    for (i = 0; i < count; i++) {
        timeSorted[i] = runs[i];
    }

    for (i = 0; i < count - 1; i++) {
        int j;

        for (j = 0; j < count - i - 1; j++) {
            if (timeSorted[j].time > timeSorted[j + 1].time) {
                Run temporary = timeSorted[j];
                timeSorted[j] = timeSorted[j + 1];
                timeSorted[j + 1] = temporary;
            }
        }
    }
}

//WRITTEN WITHOUT AI
void calculateStats(const Run *runs, int count, double *averageTime, double *averageDistance, double *averagePace, double *slope)
{
    if (count <= 0) {
        *averageTime = 0.0;
        *averageDistance = 0.0;
        *averagePace = 0.0;
        *slope = 0.0;
        return;
    }

    int i;
    double totalTime = 0.0;
    double totalDistance = 0.0;
    double totalPace = 0.0;

    double paceIncrease = 0.0;

    for (i = 0; i < count; i++) {
        totalTime += runs[i].time;
        totalDistance += runs[i].distance;
        
        if (runs[i].time > 0.0) {
            totalPace += runs[i].distance / runs[i].time;
        } else {
            totalPace += 0.0;
        }

        if ((runs[i].time > 0.0) && (i > 0) && (runs[i - 1].time > 0.0)) {
            paceIncrease += (runs[i].distance / runs[i].time) - (runs[i - 1].distance / runs[i - 1].time);
        }
    }

    *averageTime = totalTime / count;
    *averageDistance = totalDistance / count;
    *averagePace = totalPace / count;
    *slope = paceIncrease / count;
}

//WRITTEN WITHOUT AI
void displayReport(int count, double *averageTime, double *averageDistance, double *averagePace, double *slope, Run *timeSorted)
{
    if (count <= 0) {
        printf("No runs to report. Data file is empty.\n");
        return;
    }
    
    int i;
    int limit;

    printf("Run Report:\n");
    printf("\n\tAverage Time (seconds): %.2f\n", *averageTime);
    printf("\tAverage Distance (miles): %.2f\n", *averageDistance);
    printf("\tAverage Pace: %.2f MPH\n", *averagePace*3600);
    printf("\tAverage Pace Increase Per Run: %.2f MPH\n", *slope*3600);

    if(count < 3) {
        limit = count;
    } else {
        limit = 3;
    }

    printf("\n\tYour Top %d Pre-Run Meals Are:\n", limit);

    for (i = 0; i < limit; ++i) {
        printf("\t-%s\n", timeSorted[i].meal);
    }
}
