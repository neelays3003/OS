#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <string>
#include <climits>

using namespace std;

// FCFS – First Come First Served
int FCFS(const vector<int>& req, int head, vector<int>& order)
{
    int total = 0;
    int cur   = head;
    order.push_back(cur);

    for (int r : req) {
        total += abs(cur - r);
        cur    = r;
        order.push_back(cur);
    }
    return total;
}

// SSTF – Shortest Seek Time First
int SSTF(const vector<int>& req, int head, vector<int>& order)
{
    int n     = req.size();
    int total = 0;
    int cur   = head;
    vector<bool> visited(n, false);
    order.push_back(cur);

    for (int count = 0; count < n; ++count) {
        int minDist = INT_MAX, idx = -1;
        for (int i = 0; i < n; ++i) {
            if (!visited[i]) {
                int d = abs(cur - req[i]);
                if (d < minDist) { minDist = d; idx = i; }
            }
        }

        visited[idx]  = true;
        total        += minDist;
        cur           = req[idx];
        order.push_back(cur);
    }
    return total;
}

// SCAN (Elevator)
int SCAN(const vector<int>& req, int head, int diskSize,
         const string& dir, vector<int>& order)
{
    int total = 0;
    int cur   = head;
    vector<int> left, right;
    for (int r : req) {
        if (r < head)  left.push_back(r);
        else           right.push_back(r);
    }
    sort(left.begin(),  left.end());
    sort(right.begin(), right.end());
    order.push_back(cur);
    if (dir == "right") {
        for (int r : right) {
            total += abs(cur - r);
            cur    = r;
            order.push_back(cur);
        }
        total += abs(cur - (diskSize - 1));
        cur    = diskSize - 1;
        order.push_back(cur);
        for (int i = (int)left.size() - 1; i >= 0; --i) {
            total += abs(cur - left[i]);
            cur    = left[i];
            order.push_back(cur);
        }
    } else {                              
        for (int i = (int)left.size() - 1; i >= 0; --i) {
            total += abs(cur - left[i]);
            cur    = left[i];
            order.push_back(cur);
        }
        total += abs(cur - 0);
        cur    = 0;
        order.push_back(cur);
        for (int r : right) {
            total += abs(cur - r);
            cur    = r;
            order.push_back(cur);
        }
    }
    return total;
}

// C-SCAN (Circular SCAN)
int CSCAN(const vector<int>& req, int head, int diskSize,
          const string& dir, vector<int>& order)
{
    int total = 0;
    int cur   = head;
    vector<int> left, right;
    for (int r : req) {
        if (r < head)  left.push_back(r);
        else           right.push_back(r);
    }
    sort(left.begin(),  left.end());
    sort(right.begin(), right.end());
    order.push_back(cur);
    if (dir == "right") {
        for (int r : right) {
            total += abs(cur - r);
            cur    = r;
            order.push_back(cur);
        }
        total += abs(cur - (diskSize - 1));
        cur    = diskSize - 1;
        order.push_back(cur);
        total += abs(cur - 0);
        cur    = 0;
        order.push_back(cur);
        for (int r : left) {
            total += abs(cur - r);
            cur    = r;
            order.push_back(cur);
        }
    } else {                          
        for (int i = (int)left.size() - 1; i >= 0; --i) {
            total += abs(cur - left[i]);
            cur    = left[i];
            order.push_back(cur);
        }
        total += abs(cur - 0);
        cur    = 0;
        order.push_back(cur);
        total += abs(cur - (diskSize - 1));
        cur    = diskSize - 1;
        order.push_back(cur);
        for (int i = (int)right.size() - 1; i >= 0; --i) {
            total += abs(cur - right[i]);
            cur    = right[i];
            order.push_back(cur);
        }
    }
    return total;
}

void printSequence(const string& label, const vector<int>& order)
{
    cout << left << setw(8) << label << ": ";
    for (int i = 0; i < (int)order.size(); ++i) {
        cout << order[i];
        if (i + 1 < (int)order.size()) cout << " -> ";
    }
    cout << "\n";
}

void printComparisonTable(int fcfs, int sstf, int scan, int cscan)
{
    int w1 = 12, w2 = 20, w3 = 14;
    string sep(w1 + w2 + w3 + 4, '-');
    cout << "\n" << sep << "\n";
    cout << left << setw(w1) << "| Algorithm"
         << setw(w2) << "| Total Head Movement"
         << setw(w3) << "| Performance"
         << "|\n";
    cout << sep << "\n";
    int best = min({fcfs, sstf, scan, cscan});
    auto row = [&](const string& name, int val) {
        string perf = (val == best) ? "<-- Best" : "";
        cout << "| " << left << setw(w1 - 2) << name
             << "| " << setw(w2 - 2) << val
             << "| " << setw(w3 - 2) << perf << "|\n";
    };
    row("FCFS",   fcfs);
    row("SSTF",   sstf);
    row("SCAN",   scan);
    row("C-SCAN", cscan);
    cout << sep << "\n";
}

// main
int main()
{
    cout << "========================================\n";
    cout << "   Disk Scheduling Algorithms (C++)   \n";
    cout << "========================================\n\n";
    int n;
    cout << "Enter number of requests: ";
    cin >> n;
    vector<int> req(n);
    cout << "Enter request queue (space-separated): ";
    for (int i = 0; i < n; ++i) cin >> req[i];
    int head;
    cout << "Enter initial head position: ";
    cin >> head;
    int diskSize;
    cout << "Enter disk size (number of cylinders): ";
    cin >> diskSize;
    string dir;
    cout << "Enter initial direction (left / right): ";
    cin >> dir;
    while (dir != "left" && dir != "right") {
        cout << "Invalid direction. Enter 'left' or 'right': ";
        cin >> dir;
    }
    cout << "\n------------------------------------------------------------\n";
    cout << "Request Queue : ";
    for (int r : req) cout << r << " ";
    cout << "\nInitial Head  : " << head;
    cout << "\nDisk Size     : " << diskSize;
    cout << "\nDirection     : " << dir;
    cout << "\n------------------------------------------------------------\n\n";

    vector<int> oFCFS, oSSTF, oSCAN, oCSCAN;

    int resFCFS  = FCFS  (req, head,                   oFCFS );
    int resSSTF  = SSTF  (req, head,                   oSSTF );
    int resSCAN  = SCAN  (req, head, diskSize, dir,    oSCAN );
    int resCSCAN = CSCAN (req, head, diskSize, dir,    oCSCAN);

    cout << "Head Movement Sequences:\n\n";
    printSequence("FCFS",   oFCFS);
    printSequence("SSTF",   oSSTF);
    printSequence("SCAN",   oSCAN);
    printSequence("C-SCAN", oCSCAN);

    cout << "\nComparison Table:\n";
    printComparisonTable(resFCFS, resSSTF, resSCAN, resCSCAN);

    cout << "\nTotal head movements:\n";
    cout << "  FCFS   = " << resFCFS  << "\n";
    cout << "  SSTF   = " << resSSTF  << "\n";
    cout << "  SCAN   = " << resSCAN  << "\n";
    cout << "  C-SCAN = " << resCSCAN << "\n";

    return 0;
}