#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "DataGenerator.h"
#include "Helper.h"

int roundToNearestInteger(const double value)
{
    return (int)(value + 0.5);
}

int generatePoissonArrival(const double lambda)
{
    const double l = exp(-lambda);
    double p = 1.0;
    int k = 0;
    double arrivalTime = 0.0;

    // Generate arrival time according to the Poisson distribution
    do
    {
        k++;
        p *= (double)rand() / (double)RAND_MAX;
    } while (p > l);

    arrivalTime = (double)k - 1.0;

    // Round the arrival time to the nearest integer
    return roundToNearestInteger(arrivalTime);
}

int generateLogNormal(const double mean, const double stddev)
{
    const double mu = log(mean * mean / sqrt(stddev * stddev + mean * mean));
    const double sigma = sqrt(log(1.0 + stddev * stddev / (mean * mean)));

    // Draw a standard normal value with the Box-Muller method. The +1 and +2 keep u1 above zero.
    const double pi = acos(-1.0);
    const double u1 = ((double)rand() + 1.0) / ((double)RAND_MAX + 2.0);
    const double u2 = ((double)rand() + 1.0) / ((double)RAND_MAX + 2.0);
    const double normal = sqrt(-2.0 * log(u1)) * cos(2.0 * pi * u2);

    // The exponential of a normal value follows the log-normal distribution
    return roundToNearestInteger(exp(mu + sigma * normal));
}

void generateProcessesData(const char* inputFile, const int numProcesses, const int fileId)
{
    // Open the output file for writing
    FILE* outputFile = fopen(inputFile, "w");
    if (outputFile == NULL)
    {
        printf("Unable to create input file.\n");
        return;
    }

    int arrivalTime = 0;
    int cpuTime = 0;
    int diskTime = 0;

    // Generate data for each process
    for (int processID = 1; processID <= numProcesses; processID++)
    {
        // Generate arrival time using a Poisson distribution
        arrivalTime += generatePoissonArrival(ARRIVAL_RATE);

        // Generate CPU time using a log-normal distribution
        cpuTime = generateLogNormal(MEAN_CPU_TIME, STDDEV_CPU_TIME);
        if (cpuTime < 1)
        {
            cpuTime = 1; // every process needs the CPU for at least one tick
        }

        // Generate disk time using a log-normal distribution
        diskTime = generateLogNormal(MEAN_DISK_TIME, STDDEV_DISK_TIME);

        // Write the process data to the output file
        (void)fprintf(outputFile, "%d %d %d %d %d\n", processID, fileId, arrivalTime, cpuTime, diskTime);
    }

    // Close the output file
    (void)fclose(outputFile);

    printf("Input file generated successfully.\n");
}