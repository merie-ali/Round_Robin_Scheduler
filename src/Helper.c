#include "Helper.h"
#include <stdio.h>
#include <stdlib.h>

#include "DataStructures.h"

int readProcessesData(FILE* sourceFile, Process_Struct* processes, const int numProcesses)
{
    if (processes == NULL)
    {
        printf("Memory allocation failed.\n");
        (void)fclose(sourceFile);
        return 0;
    }

    for (int i = 0; i < numProcesses; i++)
    {
        (void)fscanf(
            sourceFile,
            "%d %d %d %d %d",
            &processes[i].processID,
            &processes[i].fileID,
            &processes[i].arrivalTime,
            &processes[i].CPUTime,
            &processes[i].diskTime);
        processes[i].remainingCPUTime = processes[i].CPUTime;
        processes[i].turnAroundTime = 0;
        processes[i].waitingTime = 0;
        processes[i].state = NEW;
    }

    return 1;
}

void initQueue(Queue* queue, int capacity)
{
    queue->processes = malloc(capacity * sizeof(Process_Struct));
    queue->front = 0;
    queue->rear = 0;
    queue->size = 0;
    queue->capacity = capacity;
}

void enqueueArrivalQueue(ProcessSimulator* simulator, const Process_Struct* processes, const int numProcesses)
{
    for (int i = 0; i < numProcesses; ++i)
    {
        enqueue(&simulator->ArrivalQueue, processes[i]);
    }
}

void createSimulator(ProcessSimulator* simulator, const Process_Struct* processes, const int numProcesses, int quantum)
{
    // A queue never holds more than all the processes, and a device holds one at a time.
    initQueue(&simulator->ArrivalQueue, numProcesses);
    initQueue(&simulator->CPUScheduler, numProcesses);
    initQueue(&simulator->DiskScheduler, numProcesses);
    initQueue(&simulator->CPUDevice, 1);
    initQueue(&simulator->DiskDevice, 1);
    simulator->clock = 0;
    simulator->quantum = quantum;
    simulator->switchTimeLeft = 0;
    simulator->sliceTimeLeft = 0;
    simulator->diskTimeLeft = 0;

    enqueueArrivalQueue(simulator, processes, numProcesses);
}

void destroySimulator(ProcessSimulator* simulator)
{
    free(simulator->ArrivalQueue.processes);
    free(simulator->CPUScheduler.processes);
    free(simulator->DiskScheduler.processes);
    free(simulator->CPUDevice.processes);
    free(simulator->DiskDevice.processes);
}

void clearFile(const char fileName[15])
{
    FILE* file = fopen(fileName, "w");
    if (file == NULL)
    {
        printf("Failed to open the file.\n");
        return;
    }

    (void)fclose(file);
}

void enqueue(Queue* queue, Process_Struct process)
{
    queue->processes[queue->rear] = process;
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->size++;
}

Process_Struct dequeue(Queue* queue)
{
    const Process_Struct process = queue->processes[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;

    return process;
}