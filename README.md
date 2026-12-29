# Round Robin Process Scheduling Simulator

A simulator written in C that models processes sharing a CPU and a disk. You choose the time quantum, the program generates a random workload, and Python scripts chart how the quantum affects waiting time and turnaround time.

| If you want to                      | Go to                                          |
|-------------------------------------|------------------------------------------------|
| Run it for the first time           | [Tutorial](#tutorial-run-your-first-simulation) |
| Get a specific task done            | [How-to guides](#how-to-guides)                |
| Look up an argument, file or value  | [Reference](#reference)                        |
| Understand how it works             | [Explanation](#explanation)                    |

---

## Tutorial: run your first simulation

In this tutorial you build the simulator, run it, and draw a chart from its results. It takes you through one path, on Windows.

**Before you start**, you need:

- [Git](https://git-scm.com/downloads).
- GCC, for example from [MSYS2](https://www.msys2.org/). Type `gcc --version` in a Command Prompt. If you see a version number, you are ready.
- An internet connection.

### 1. Get the code

```bash
git clone https://github.com/merie-ali/Round_Robin_Scheduler.git
cd Round_Robin_Scheduler
```

### 2. Build and run

Open the folder in File Explorer and double-click `CompileAndRun.bat`.

You see `Compilation successful.`, then `Running the application`, then a long list of lines ending in `generated successfully.` The long list is expected. The program runs one simulation with your settings, then 150 more to compare quantum values.

Press any key to close the window.

### 3. Look at the results

Open `output\output.csv`. There is one row for each of the 10 processes, with no header:

```
3,1,97,88
```

This row reads: quantum 3, workload 1, the process finished 97 ticks after it arrived, and 88 of those ticks were not its own CPU time. Your numbers will be different.

### 4. Draw the charts

Double-click `Run_Simulation_Analysis.bat`. The first run sets up a Python environment and downloads the packages. If Python is missing, the script asks before it installs it. Type `Y`.

A chart opens. Close it, and a second chart opens. Close that one too. Two tables then print in the window.

### 5. Read your chart

Open `SchedulingResultAnalysis_2.png`. As the quantum grows from 1, both lines fall steeply. From about 7 onwards they are flat.

You have now built the simulator, run it and measured the effect of the quantum. To find out why the chart has that shape, read [Reading the results](#reading-the-results).

---

## How-to guides

Run all commands from the project folder.

### Change the quantum or the number of processes

1. Open `CompileAndRun.bat` in a text editor.
2. Find this line:

   ```bat
   .\Simulator 10 ".\input\input_file.txt" 3 ".\output\output.csv"
   ```

3. Change `10` (number of processes) or `3` (quantum).
4. Save the file and run it.

These two values affect only `output.csv`. The charts always come from the evaluation, which has its own settings.

### Change the quantum values in the charts

1. Open `src/Evaluation.c`.
2. Change `minQuantum` and `maxQuantum`.
3. Run `CompileAndRun.bat`, then `Run_Simulation_Analysis.bat`.

### Change the workload

1. Open `src/Helper.h`.
2. Change the [workload constants](#workload-constants).
3. Run `CompileAndRun.bat`, then `Run_Simulation_Analysis.bat`.

### Start with a clean output file

Delete `output/output.csv`. Each run adds to it. `log.csv` is cleared for you.

### Reinstall the Python packages

Delete the `myenv` folder, then run `Run_Simulation_Analysis.bat`.

### Run on Linux or macOS

The `.bat` files run only on Windows. These commands were tested on Linux. They have not been tested on macOS.

1. Install the tools.

   ```bash
   # Ubuntu or Debian
   sudo apt install build-essential python3 python3-venv

   # macOS
   xcode-select --install
   brew install python
   ```

2. Build and run.

   ```bash
   mkdir -p input output
   gcc -o Simulator src/*.c -lm
   ./Simulator 10 input/input_file.txt 3 output/output.csv
   ```

3. Draw the charts.

   ```bash
   python3 -m venv myenv
   . myenv/bin/activate
   python -m pip install -r requirements.txt
   python Plot_Data_1.py
   python Plot_Data_2.py
   python Print_Tables.py
   deactivate
   ```

### Build the code documentation

You need [Doxygen](https://www.doxygen.nl/download.html).

**Windows:** double-click `DoxygenGeneration.bat`. If Doxygen is missing, the script offers to install it. Then open `Docs\html\index.html`.

**Linux or macOS:**

```bash
doxygen Docs/Doxyfile
```

Then open `Docs/html/index.html`.

**With the Doxygen GUI:** in Doxywizard, choose **File > Open**, select `Docs/Doxyfile`, go to the **Run** tab and click **Run doxygen**.

---

## Reference

### Requirements

| Tool     | Needed for                 |
|----------|----------------------------|
| GCC      | Building the simulator     |
| Python 3 | Charts and tables          |
| pandas, matplotlib, tabulate | Charts and tables (installed from `requirements.txt`) |
| Doxygen  | Building the code documentation |

### Command line

```
Simulator <number_of_processes> <input_file> <quantum> <output_trace_file>
```

| Argument              | Value in `CompileAndRun.bat` | Meaning |
|-----------------------|------------------------------|---------|
| `number_of_processes` | `10`                         | Processes in the single run. A whole number, 1 or higher. |
| `input_file`          | `.\input\input_file.txt`     | The program writes the generated workload here and reads it back. An existing file is overwritten. |
| `quantum`             | `3`                          | Time slice. A whole number, 1 or higher. |
| `output_trace_file`   | `.\output\output.csv`        | Results of the single run. New rows are added to the end. |

The folders for both files must already exist.

### Scripts

| Script                        | What it does |
|-------------------------------|--------------|
| `CompileAndRun.bat`           | Creates `input` and `output`, builds `Simulator`, runs it |
| `Run_Simulation_Analysis.bat` | Sets up `myenv` and runs the three Python scripts |
| `DoxygenGeneration.bat`       | Builds the HTML documentation and copies `src` into `Docs` |
| `Plot_Data_1.py`              | Charts the average over all processes for each quantum. Saves `SchedulingResultAnalysis_1.png` |
| `Plot_Data_2.py`              | Averages each workload first, then charts. Saves `SchedulingResultAnalysis_2.png` |
| `Print_Tables.py`             | Prints two tables. Saves `waiting_time_table.png` and `completion_time_table.png` |

### Files the simulator writes

| File | Columns | Notes |
|------|---------|-------|
| `input_file.txt`, `trace1.txt` to `trace5.txt` | `processID fileID arrivalTime CPUTime diskTime` | Space separated |
| `output.csv` | `quantum,fileID,turnAroundTime,waitingTime` | No header row |
| `log.csv` | `quantum,fileID,turnAroundTime,waitingTime` | Header row, rewritten on each run, 7,500 data rows by default |

### Metrics

All times are in clock ticks.

| Metric | Definition |
|--------|------------|
| Turnaround time (also called completion time) | Finish time minus arrival time |
| Waiting time | Turnaround time minus CPU time. It includes time in both queues, disk time and context switches |

### Workload constants

Defined in `src/Helper.h`.

| Constant           | Default | Meaning |
|--------------------|---------|---------|
| `ARRIVAL_RATE`     | `0.5`   | Mean of the Poisson draw for the gap between two arrivals |
| `MEAN_CPU_TIME`    | `10.0`  | Mean CPU time |
| `STDDEV_CPU_TIME`  | `1.0`   | Spread of CPU time |
| `MEAN_DISK_TIME`   | `5.0`   | Mean disk time |
| `STDDEV_DISK_TIME` | `0.5`   | Spread of disk time |
| `CONTEXT_SWITCH_TIME` | `1`  | Ticks the CPU spends switching to a process |

### Evaluation constants

Defined in `src/Evaluation.c`.

| Constant        | Default | Meaning |
|-----------------|---------|---------|
| `numTraceFiles` | `5`     | Workloads per quantum. The file names are listed separately in `traceFileNames` |
| `numProcesses`  | `50`    | Processes per workload |
| `minQuantum`    | `1`     | First quantum tested |
| `maxQuantum`    | `30`    | Last quantum tested |

### Project layout

```
Round_Robin_Scheduler/
├── src/
│   ├── Main.c                  Entry point and command line
│   ├── DataStructures.h        Process, queue and simulator types
│   ├── DataGenerator.c/.h      Random workload generation
│   ├── Scheduler.c/.h          Simulation loop
│   ├── Evaluation.c/.h         Runs across a range of quantum values
│   └── Helper.c/.h             Queues, simulator setup, file reading, constants
├── Docs/
│   ├── Doxyfile                Doxygen settings
│   └── mainpage.dox            Main page text for Doxygen
├── CompileAndRun.bat
├── Run_Simulation_Analysis.bat
├── DoxygenGeneration.bat
├── Plot_Data_1.py
├── Plot_Data_2.py
├── Print_Tables.py
└── requirements.txt
```

### Data structures

| Type               | Holds |
|--------------------|-------|
| `Process_Struct`   | One process: `processID`, `fileID`, `arrivalTime`, `CPUTime`, `diskTime`, `remainingCPUTime`, `turnAroundTime`, `waitingTime`, `state` |
| `Queue`            | A circular array of processes with `front`, `rear`, `size` and `capacity` |
| `ProcessSimulator` | Five queues, the `clock`, the `quantum`, and countdowns for the context switch, time slice and disk |
| `Process_State_T`  | `NEW`, `READY`, `RUNNING`, `WAITING` |

For each field and function, [build the code documentation](#build-the-code-documentation).

### Code conventions

- `camelCase` for functions, variables and parameters.
- `UPPER_SNAKE_CASE` for constants.
- `Pascal_Snake_Case` for types.
- Functions have Doxygen `///` comments, including the system calls they make and what those return. Struct members use `///<`.

---

## Explanation

### Round Robin in brief

In Round Robin scheduling, each ready process gets the CPU for at most one time quantum. If it has not finished by then, it is interrupted and goes to the back of the ready queue, and the next process takes its turn. No process can keep the CPU to itself.

The size of the quantum is the trade-off. A very small quantum means constant switching. A very large one behaves like First-Come, First-Served. This project exists to measure that trade-off.

### The simulation model

The simulator keeps a clock and moves processes between five queues.

| Queue           | Role |
|-----------------|------|
| `ArrivalQueue`  | Processes that have not arrived yet |
| `CPUScheduler`  | The ready queue |
| `CPUDevice`     | The process on the CPU |
| `DiskScheduler` | Processes waiting for the disk |
| `DiskDevice`    | The process using the disk |

A run goes like this: check the arguments, generate a workload, write it to the input file, read it back, simulate it, then run the evaluation.

The model follows these rules:

- Giving the CPU to a process costs one tick (the context switch).
- Each process uses the disk once, after half of its CPU time.
- The disk works at the same time as the CPU, one process at a time, in arrival order.
- A process that leaves the disk goes to the back of the ready queue.
- On the same tick, new arrivals join the ready queue first, then a process back from the disk, then a preempted process.

### The main loop

`simulateProcesses()` moves arrived processes to the ready queue, lets the CPU and disk work, hands out free devices and advances the clock.

```mermaid
flowchart TD
    A(["Start"]) --> B{"Simulator empty?"}
    B -- Yes --> Z["Close trace file"] --> END(["End"])
    B -- No --> C{"New arrivals?<br/>arrivalTime ≤ clock"}
    C -- Yes --> D["Move to CPU ready queue<br/>state = READY"] --> C
    C -- No --> E["CPU and disk execute<br/>their current processes"]
    E --> F{"CPU free and a process<br/>waiting for it?"}
    F -- Yes --> G["Dispatch to CPU<br/>state = RUNNING"] --> H
    F -- No --> H{"Disk free and a process<br/>waiting for it?"}
    H -- Yes --> I["Dispatch to disk<br/>state = WAITING"] --> J
    H -- No --> J["clock + 1"]
    J --> B
```

### A turn on the CPU

`runCPUProcess()` runs the process for one tick. A turn lasts up to one time slice: the quantum or the CPU time left, whichever is smaller. It ends early when the process reaches its disk step. The diagram shows what happens at the end of a turn.

```mermaid
flowchart TD
    A(["runCPUProcess()"]) --> B["Take process from CPU device"]
    B --> C["timeSlice = min(remainingCPUTime, quantum)"]
    C --> D{"All CPU time<br/>completed?"}
    D -- Yes --> E["Compute turnaround<br/>and waiting time"] --> F["Log metrics to trace file"]
    D -- No --> G{"Reached 50%<br/>of CPU time?"}
    G -- Yes --> H["Send to disk queue<br/>then clear diskTime"]
    G -- No --> I["Preempt: back to the end<br/>of the CPU ready queue"]
```

### Reading the results

One evaluation run with the default settings gave these averages. Your numbers will differ slightly, because each run generates a new workload.

| Quantum    | Turnaround time | Waiting time |
|:----------:|----------------:|-------------:|
| 1          | 898.2           | 888.1        |
| 2          | 677.5           | 667.4        |
| 3          | 606.1           | 596.0        |
| 5          | 457.0           | 446.9        |
| 7 to 30    | 446.8           | 436.7        |

The shape has two causes:

- Every turn starts with a context switch, so a small quantum spends much of the time switching.
- The disk step splits each process's CPU time into two parts, usually about five ticks each. Once the quantum is longer than those parts, no process is preempted, so a larger quantum changes nothing.

A small quantum also gets each process its first turn sooner. The simulator does not measure that response time, so the charts show the cost of a small quantum and not its benefit.
