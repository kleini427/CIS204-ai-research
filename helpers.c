#include "helpers.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int loadRuns(Run **runs, int *count, int *capacity, const char *filename)
{
    FILE *file = fopen(filename, "r");
    char line[256];

    if (file == NULL) {
        return 0;
    }

    *count = 0;

    if (*capacity == 0) {
        *capacity = 4;
        *runs = (Run *)malloc((size_t)*capacity * sizeof(Run));
        if (*runs == NULL) {
            *capacity = 0;
            fclose(file);
            return 0;
        }
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        Run run;
        char extra;

        if (sscanf(line, "%11[^\t]\t%d\t%lf\t%63[^\r\n]",
                   run.date, &run.time, &run.distance, run.meal) != 4) {
            continue;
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
    Run run;
    int c;

    printf("Date (MM-DD-YYYY): ");
    if (scanf(" %11[^\n]", run.date) != 1) {
        printf("Invalid date input.\n");
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        return;
    }

    while ((c = getchar()) != '\n' && c != EOF) {
    }

    printf("Run time in seconds: ");
    if (scanf(" %d", &run.time) != 1 || run.time <= 0) {
        printf("Invalid input. Run time must be greater than zero.\n");
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        return;
    }

    printf("Distance: ");
    if (scanf(" %lf", &run.distance) != 1 || !(run.distance > 0.0)) {
        printf("Invalid input. Distance must be greater than zero.\n");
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
            printf("Unable to allocate memory for the new run.\n");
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
    FILE *file = fopen(filename, "w");
    int i;

    if (file == NULL) {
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

//Written without AI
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

    double firstTime = runs[0].time;
    double lastTime = runs[count - 1].time;

    for (i = 0; i < count; i++) {
        totalTime += runs[i].time;
        totalDistance += runs[i].distance;
        
        if (runs[i].distance > 0.0) {
            totalPace += runs[i].time / runs[i].distance;
        } else {
            totalPace += 0.0;
        }
    }
    *averageTime = totalTime / count;
    *averageDistance = totalDistance / count;
    *averagePace = totalPace / count;

    if (totalDistance == 0.0) {
        *slope = 0.0;
    } else {
        *slope = ((firstTime - lastTime) / totalDistance);
    }
}

//Written without AI
void displayReport(const Run *runs, int count, double *averageTime, double *averageDistance, double *averagePace, double *slope, Run *timeSorted)
{
    if (count <= 0) {
        printf("No runs to report.\n");
        return;
    }
    
    int i;
    int limit;

    printf("Run Report:\n");
    printf("\n\tAverage Time: %.2f\n", *averageTime);
    printf("\tAverage Distance: %.2f\n", *averageDistance);
    printf("\tAverage Pace: %.2f\n", *averagePace);
    printf("\tAverage Time Decrease Per Run: %.2f\n", *slope);

    if(count < 3) {
        limit = count;
    } else {
        limit = 3;
    }

    printf("\n\tYour Top %d Pre-Run Meals Are:\n", limit);

    for (i = 0; i < limit; ++i) {
        printf("\t\t-%s\n", timeSorted[i].meal);
    }
}
