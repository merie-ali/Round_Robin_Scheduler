#include "DataStructures.h"

#include <stdio.h>
#include <stdlib.h>

#include "Helper.h"

int minimum(int a, int b)
{
    return (a < b) ? a : b;
}

void enqueueCPU(ProcessSimulator* simulator, Process_Struct process)
{
    enqueue(&simulator->CPUDevice, process);
}

void enqueueDisk(ProcessSimulator* simulator, Process_Struct process)
{
    enqueue(&simulator->DiskDevice, process);
}

void scheduleCPUProcess(ProcessSimulator* simulator, Process_Struct process)
{
    enqueue(&simulator->CPUScheduler, process);
}

void scheduleDiskProcess(ProcessSimulator* simulator, Process_Struct process)
{
    enqueue(&simulator->DiskScheduler, process);
}

int roundTime(double value)
{
    return (int)(value + 0.5);
}

void runCPUProcess(ProcessSimulator* simulator, FILE* outputFile)
{
    // The CPU does no useful work while it is still switching to the process.
    if (simulator->switchTimeLeft > 0)
    {
        simulator->switchTimeLeft--;
        return;
    }

    // Run the process for one clock tick.
    Process_Struct* runningProcess = &simulator->CPUDevice.processes[simulator->CPUDevice.front];
    runningProcess->remainingCPUTime--;
    simulator->sliceTimeLeft--;

    // A process asks for the disk once, after using half of its CPU time.
    const int usedCPUTime = runningProcess->CPUTime - runningProcess->remainingCPUTime;
    const int needsDisk = runningProcess->diskTime > 0 && runningProcess->remainingCPUTime > 0
                          && usedCPUTime >= roundTime(runningProcess->CPUTime / 2.0);

    // The process keeps the CPU until it finishes, needs the disk, or uses up its quantum.
    if (runningProcess->remainingCPUTime > 0 && !needsDisk && simulator->sliceTimeLeft > 0)
    {
        return;
    }

    Process_Struct currentProcess = dequeue(&simulator->CPUDevice);

    if (currentProcess.remainingCPUTime <= 0)
    {
        // Update turnAroundTime
        currentProcess.turnAroundTime = simulator->clock - currentProcess.arrivalTime;

        // Update waitingTime
        currentProcess.waitingTime = currentProcess.turnAroundTime - currentProcess.CPUTime;

        // Log processing details and other process metrics for further analysis.
        (void)fprintf(
            outputFile,
            "%d,%d,%d,%d\n",
            simulator->quantum,
            currentProcess.fileID,
            currentProcess.turnAroundTime,
            currentProcess.waitingTime);
    }
    else if (needsDisk)
    {
        currentProcess.state = WAITING;
        scheduleDiskProcess(simulator, currentProcess);
    }
    else
    {
        // Preempted: go to the back of the ready queue.
        currentProcess.state = READY;
        scheduleCPUProcess(simulator, currentProcess);
    }
}

void runDiskProcess(ProcessSimulator* simulator)
{
    // Run the disk operation for one clock tick.
    simulator->diskTimeLeft--;
    if (simulator->diskTimeLeft > 0)
    {
        return;
    }

    // The operation is done, so the process waits for the CPU again.
    Process_Struct currentProcess = dequeue(&simulator->DiskDevice);
    currentProcess.diskTime = 0;
    currentProcess.state = READY;
    scheduleCPUProcess(simulator, currentProcess);
}

void simulateProcesses(ProcessSimulator* simulator, const char* outputTraceFile)
{
    const char* fileName = (outputTraceFile == NULL) ? "log.csv" : outputTraceFile;

    // If the evaluator is running
    FILE* traceFile = fopen(fileName, "a");

    // could not open the file
    if (traceFile == NULL)
    {
        printf("Unable to create trace file.\n");
        return;
    }

    while (simulator->ArrivalQueue.size > 0 || simulator->CPUScheduler.size > 0 || simulator->CPUDevice.size > 0
           || simulator->DiskScheduler.size > 0 || simulator->DiskDevice.size > 0)
    {
        // Check and enqueue processes from the Arrival Queue
        while (simulator->ArrivalQueue.size > 0
               && simulator->ArrivalQueue.processes[simulator->ArrivalQueue.front].arrivalTime <= simulator->clock)
        {
            Process_Struct process = dequeue(&simulator->ArrivalQueue);
            process.state = READY;
            scheduleCPUProcess(simulator, process);
        }

        // Check and run processes on the Disk
        if (simulator->DiskDevice.size > 0)
        {
            runDiskProcess(simulator);
        }

        // Check and run processes on the CPU
        if (simulator->CPUDevice.size > 0)
        {
            runCPUProcess(simulator, traceFile);
        }

        // Schedule processes from the CPU Scheduler to the CPU
        if (simulator->CPUDevice.size == 0 && simulator->CPUScheduler.size > 0)
        {
            Process_Struct process = dequeue(&simulator->CPUScheduler);
            process.state = RUNNING;
            simulator->switchTimeLeft = CONTEXT_SWITCH_TIME;
            simulator->sliceTimeLeft = minimum(simulator->quantum, process.remainingCPUTime);
            enqueueCPU(simulator, process);
        }

        // Schedule processes from the Disk Scheduler to the Disk
        if (simulator->DiskDevice.size == 0 && simulator->DiskScheduler.size > 0)
        {
            Process_Struct process = dequeue(&simulator->DiskScheduler);
            simulator->diskTimeLeft = process.diskTime;
            enqueueDisk(simulator, process);
        }

        // Increment clock time
        simulator->clock++;
    }

    (void)fclose(traceFile);
    printf("Output file generated successfully.\n");
}
