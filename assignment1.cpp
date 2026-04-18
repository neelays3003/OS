#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>
#include <climits>

using namespace std;

/* ===================== PROCESS STRUCT ===================== */
struct Process
{
    int pid;     // Process ID
    int at;      // Arrival Time
    int bt;      // Burst Time
    int rt;      // Remaining Time
    int pr;      // Priority
    int ct = 0;  // Completion Time
    int tat = 0; // Turnaround Time
    int wt = 0;  // Waiting Time
};

void displayTable(const vector<Process> &processes, bool showPriority = false)
{
    double totalTAT = 0, totalWT = 0;

    if (showPriority)
        cout << "\nPID   AT   BT   PR   CT   TAT   WT\n";
    else
        cout << "\nPID   AT   BT   CT   TAT   WT\n";

    cout << "------------------------------------------\n";

    for (const auto &p : processes)
    {
        cout << setw(3) << p.pid
             << setw(6) << p.at
             << setw(6) << p.bt;

        if (showPriority)
            cout << setw(6) << p.pr;

        cout << setw(6) << p.ct
             << setw(6) << p.tat
             << setw(6) << p.wt << "\n";

        totalTAT += p.tat;
        totalWT += p.wt;
    }

    cout << "------------------------------------------\n";
    cout << "Average Turnaround Time = " << totalTAT / processes.size() << endl;
    cout << "Average Waiting Time    = " << totalWT / processes.size() << endl;
    cout << "====================================================\n\n";
}

/* ===================== FCFS ===================== */
void runFCFS(vector<Process> processes)
{
    sort(processes.begin(), processes.end(),
         [](const Process &a, const Process &b)
         { return a.at < b.at; });

    int currentTime = 0;

    for (auto &p : processes)
    {
        currentTime = max(currentTime, p.at);
        currentTime += p.bt;

        p.ct = currentTime;
        p.tat = p.ct - p.at;
        p.wt = p.tat - p.bt;
    }

    cout << "\n--- First Come First Serve (FCFS) ---";
    displayTable(processes);
}

/* ===================== SJF (NON-PREEMPTIVE) ===================== */
void runSJF(vector<Process> processes)
{
    int completed = 0, time = 0, n = processes.size();

    while (completed < n)
    {
        int idx = -1, minBT = INT_MAX;

        for (int i = 0; i < n; i++)
        {
            if (processes[i].at <= time && processes[i].ct == 0)
            {
                if (processes[i].bt < minBT)
                {
                    minBT = processes[i].bt;
                    idx = i;
                }
            }
        }

        if (idx == -1)
        {
            time++;
            continue;
        }

        time += processes[idx].bt;

        processes[idx].ct = time;
        processes[idx].tat = time - processes[idx].at;
        processes[idx].wt = processes[idx].tat - processes[idx].bt;

        completed++;
    }

    cout << "\n--- Shortest Job First (Non-Preemptive) ---";
    displayTable(processes);
}

/* ===================== SRTF (PREEMPTIVE SJF) ===================== */
void runSRTF(vector<Process> processes)
{
    int completed = 0, time = 0, n = processes.size();

    while (completed < n)
    {
        int idx = -1, minRT = INT_MAX;

        for (int i = 0; i < n; i++)
        {
            if (processes[i].at <= time && processes[i].rt > 0)
            {
                if (processes[i].rt < minRT)
                {
                    minRT = processes[i].rt;
                    idx = i;
                }
            }
        }

        if (idx == -1)
        {
            time++;
            continue;
        }

        processes[idx].rt--;
        time++;

        if (processes[idx].rt == 0)
        {
            processes[idx].ct = time;
            processes[idx].tat = time - processes[idx].at;
            processes[idx].wt = processes[idx].tat - processes[idx].bt;
            completed++;
        }
    }

    cout << "\n--- Shortest Remaining Time First (SRTF) ---";
    displayTable(processes);
}

/* ===================== PRIORITY (NON-PREEMPTIVE) ===================== */
void runPriority(vector<Process> processes)
{
    int completed = 0, time = 0, n = processes.size();

    while (completed < n)
    {
        int idx = -1, bestPriority = INT_MAX;

        for (int i = 0; i < n; i++)
        {
            if (processes[i].at <= time && processes[i].ct == 0)
            {
                if (processes[i].pr < bestPriority)
                {
                    bestPriority = processes[i].pr;
                    idx = i;
                }
            }
        }

        if (idx == -1)
        {
            time++;
            continue;
        }

        time += processes[idx].bt;

        processes[idx].ct = time;
        processes[idx].tat = time - processes[idx].at;
        processes[idx].wt = processes[idx].tat - processes[idx].bt;

        completed++;
    }

    cout << "\n--- Priority Scheduling (Non-Preemptive) ---";
    displayTable(processes, true);
}

/* ===================== PRIORITY (PREEMPTIVE) ===================== */
void runPriorityPreemptive(vector<Process> processes)
{
    int completed = 0, time = 0, n = processes.size();

    while (completed < n)
    {
        int idx = -1, bestPriority = INT_MAX;

        for (int i = 0; i < n; i++)
        {
            if (processes[i].at <= time && processes[i].rt > 0)
            {
                if (processes[i].pr < bestPriority)
                {
                    bestPriority = processes[i].pr;
                    idx = i;
                }
            }
        }

        if (idx == -1)
        {
            time++;
            continue;
        }

        processes[idx].rt--;
        time++;

        if (processes[idx].rt == 0)
        {
            processes[idx].ct = time;
            processes[idx].tat = time - processes[idx].at;
            processes[idx].wt = processes[idx].tat - processes[idx].bt;
            completed++;
        }
    }

    cout << "\n--- Priority Scheduling (Preemptive) ---";
    displayTable(processes, true);
}

/* ===================== ROUND ROBIN ===================== */
void runRoundRobin(vector<Process> processes, int quantum)
{
    sort(processes.begin(), processes.end(),
         [](const Process &a, const Process &b)
         { return a.at < b.at; });

    queue<int> readyQueue;
    int n = processes.size(), time = processes[0].at, completed = 0;

    vector<bool> inQueue(n, false);

    readyQueue.push(0);
    inQueue[0] = true;

    while (completed < n)
    {
        if (readyQueue.empty())
        {
            for (int i = 0; i < n; i++)
            {
                if (!inQueue[i] && processes[i].rt > 0)
                {
                    readyQueue.push(i);
                    inQueue[i] = true;
                    time = processes[i].at;
                    break;
                }
            }
        }

        int idx = readyQueue.front();
        readyQueue.pop();

        int execTime = min(quantum, processes[idx].rt);
        processes[idx].rt -= execTime;
        time += execTime;

        if (processes[idx].rt == 0)
        {
            processes[idx].ct = time;
            completed++;
        }

        for (int i = 0; i < n; i++)
        {
            if (!inQueue[i] && processes[i].at <= time && processes[i].rt > 0)
            {
                readyQueue.push(i);
                inQueue[i] = true;
            }
        }

        if (processes[idx].rt > 0)
            readyQueue.push(idx);
    }

    for (auto &p : processes)
    {
        p.tat = p.ct - p.at;
        p.wt = p.tat - p.bt;
    }

    cout << "\n--- Round Robin Scheduling ---";
    displayTable(processes);
}

/* ===================== MAIN FUNCTION ===================== */
int main()
{
    int n, quantum;

    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> base(n), p1, p2, p3, p4, p5, p6;

    for (int i = 0; i < n; i++)
    {
        base[i].pid = i + 1;
        cout << "Enter Arrival Time and Burst Time for P" << i + 1 << ": ";
        cin >> base[i].at >> base[i].bt;
        base[i].rt = base[i].bt;
    }

    p1 = p2 = p3 = p4 = p5 = p6 = base;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter Priority for P" << i + 1 << ": ";
        cin >> p4[i].pr;
        p5[i].pr = p6[i].pr = p4[i].pr;
    }

    cout << "Enter Time Quantum for Round Robin: ";
    cin >> quantum;

    runFCFS(p1);
    runSJF(p2);
    runSRTF(p3);
    runPriority(p4);
    runPriorityPreemptive(p5);
    runRoundRobin(p6, quantum);

    return 0;
}