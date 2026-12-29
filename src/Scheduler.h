/// @file Scheduler.h
///	@brief The "Scheduler.h" header file declares several functions related to process scheduling and simulation.
///	@author **Ali Merie**
/// @date 11/22/2023

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "DataStructures.h"

/// Runs the process on the CPU for one clock tick.
///
/// The CPU first spends CONTEXT_SWITCH_TIME ticks switching to a new process. After that, each call
/// takes one tick from the process's remaining CPU time and from its time slice.
///
/// The turn ends when one of these happens, in this order of priority:
/// 1. The process has used all of its CPU time. Its turnaround time and waiting time are calculated
///    and written to the output file.
/// 2. The process has used half of its CPU time and still needs the disk. It moves to the disk queue.
/// 3. The time slice is used up. The process is preempted and moves to the back of the ready queue.
///
/// ## System Calls
/// 1. **fprintf:** Returns the number of characters written, or a negative value if an error occurs.
///
/// @param simulator A pointer to the ProcessSimulator.
/// @param outputFile A pointer to the output file where process metrics will be logged.
void runCPUProcess(ProcessSimulator* simulator, FILE* outputFile);

/// Simulates the execution of processes in the ProcessSimulator.
///
/// The simulation runs until every queue is empty. On each clock tick it:
/// 1. Moves processes that have arrived from the arrival queue to the back of the ready queue.
/// 2. Runs the disk for one tick. The disk works at the same time as the CPU.
/// 3. Runs the CPU for one tick.
/// 4. Gives a free CPU to the process at the front of the ready queue.
/// 5. Gives a free disk to the process at the front of the disk queue.
/// 6. Advances the clock by one.
///
/// Because arrivals are handled first, a new process joins the ready queue ahead of a process that is
/// preempted on the same tick.
///
/// ## System Calls
/// 1. **fopen:** Returns a pointer to the FILE structure representing the opened file or NULL if an error occurs.
/// 2. **fclose:** Returns 0 on success and EOF if an error occurs.
///
/// @param simulator A pointer to the ProcessSimulator.
/// @param outputTraceFile The output trace file path. If NULL, "log.csv" is used as the default file name.
void simulateProcesses(ProcessSimulator* simulator, const char* outputTraceFile);

/// Runs the disk operation for one clock tick.
///
/// When the operation is finished, the process moves to the back of the ready queue.
///
/// @param simulator A pointer to the ProcessSimulator.
void runDiskProcess(ProcessSimulator* simulator);

/// This function compares two integers and returns the smaller of the two.
///
/// @param a The first integer.
/// @param b The second integer.
/// @return The minimum value between a and b.
int minimum(int a, int b);

/// Enqueues a process into the CPU device queue of a ProcessSimulator.
///
/// This function enqueues a process into the CPU device queue of a ProcessSimulator
/// by adding it to the end of the queue.
///
/// @param simulator A pointer to the ProcessSimulator.
/// @param process The Process_Struct to be enqueued.
void enqueueCPU(ProcessSimulator* simulator, Process_Struct process);

/// Enqueues a process into the disk device queue of a ProcessSimulator.
///
/// This function enqueues a process into the disk device queue of a ProcessSimulator
/// by adding it to the end of the queue.
///
/// @param simulator A pointer to the ProcessSimulator.
/// @param process The Process_Struct to be enqueued.
void enqueueDisk(ProcessSimulator* simulator, Process_Struct process);

/// Schedules a process to the CPU scheduler queue of a ProcessSimulator.
///
/// This function schedules a process to the CPU scheduler queue of a ProcessSimulator
/// by adding it to the end of the queue.
///
/// @param simulator A pointer to the ProcessSimulator.
/// @param process The Process_Struct to be scheduled.
void scheduleCPUProcess(ProcessSimulator* simulator, Process_Struct process);

/// Schedules a process to the disk scheduler queue of a ProcessSimulator.
///
/// This function schedules a process to the disk scheduler queue of a ProcessSimulator
/// by adding it to the end of the queue.
///
/// @param simulator A pointer to the ProcessSimulator.
/// @param process The Process_Struct to be scheduled.
void scheduleDiskProcess(ProcessSimulator* simulator, Process_Struct process);

/// Rounds a double value to the nearest integer.
///
/// This function rounds a double value to the nearest integer using the standard rounding rule.
/// For example, 2.3 would be rounded to 2, and 2.7 would be rounded to 3.
///
/// @param value The double value to be rounded.
/// @return The rounded integer value.
int roundTime(double value);

#endif // SCHEDULER_H