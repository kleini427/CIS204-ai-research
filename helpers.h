#ifndef HELPERS_H
#define HELPERS_H

typedef struct {
    int time;
    double distance;
    char meal[64];
    char date[12];
} Run;

int loadRuns(Run **runs, int *count, int *capacity, const char *filename);
void addRun(Run **runs, int *count, int *capacity);
int saveRuns(const Run *runs, int count, const char *filename);
void sortByTime(Run *runs, Run *timeSorted, int count);
void calculateStats(const Run *runs, int count, double *averageTime, double *averageDistance, double *averagePace, double *slope);
void displayReport(const Run *runs, int count, double *averageTime, double *averageDistance, double *averagePace, double *slope, Run *timeSorted);

#endif
