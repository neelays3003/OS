#include<iostream>
#include<vector>
#include<algorithm>
#include<map>
#include<iomanip>
using namespace std;

bool isPresent(vector<int>& frames, int page) {
    for(int f : frames)
        if(f == page) return true;
    return false;
}

void printHorizontal(vector<int>& ref, vector<vector<int>>& history, vector<char>& faults, int numFrames) {
    int n = ref.size();
    int w = 3;

    cout << "Page  : ";
    for(int i = 0; i < n; i++) cout << setw(w) << ref[i];
    cout << "\n";

    for(int f = 0; f < numFrames; f++) {
        cout << "F" << f+1 << "    : ";
        for(int i = 0; i < n; i++) {
            if(f < (int)history[i].size())
                cout << setw(w) << history[i][f];
            else
                cout << setw(w) << "-";
        }
        cout << "\n";
    }

    cout << "Fault : ";
    for(int i = 0; i < n; i++)
        cout << setw(w) << (faults[i] != ' ' ? '*' : ' ');
    cout << "\n";
}

int fcfsFaults(vector<int>& ref, int numFrames) {
    vector<int> frames;
    int faults = 0;
    for(int idx = 0; idx < (int)ref.size(); idx++) {
        int page = ref[idx];
        if(!isPresent(frames, page)) {
            faults++;
            if((int)frames.size() < numFrames)
                frames.push_back(page);
            else {
                frames.erase(frames.begin());
                frames.push_back(page);
            }
        }
    }
    return faults;
}

int FCFS(vector<int>& ref, int numFrames) {
    vector<int> frames;
    int faults = 0;
    int n = ref.size();
    vector<vector<int>> history(n);
    vector<char> faultMarks(n, ' ');

    for(int idx = 0; idx < n; idx++) {
        int page = ref[idx];
        if(!isPresent(frames, page)) {
            faults++;
            faultMarks[idx] = '*';
            if((int)frames.size() < numFrames)
                frames.push_back(page);
            else {
                frames.erase(frames.begin());
                frames.push_back(page);
            }
        }
        history[idx] = frames;
    }

    cout << "\n--- FCFS ---\n";
    printHorizontal(ref, history, faultMarks, numFrames);
    cout << "Page Faults = " << faults << "\n";

    cout << "\n--- BELADY'S ANOMALY CHECK (FCFS) ---\n";
    cout << left << setw(10) << "Frames" << setw(15) << "Page Faults" << "Anomaly?\n";
    cout << string(38, '-') << "\n";

    bool anomalyFound = false;
    int prevFaults = fcfsFaults(ref, numFrames);
    cout << setw(10) << numFrames << setw(15) << prevFaults << endl;

    for(int f = numFrames + 1; f <= numFrames + 4; f++) {
        int curFaults = fcfsFaults(ref, f);
        bool anomaly = curFaults > prevFaults;
        if(anomaly) anomalyFound = true;

        cout << setw(10) << f
             << setw(15) << curFaults
             << (anomaly ? "<-- ANOMALY DETECTED (faults increased!)" : "") << "\n";

        prevFaults = curFaults;
    }

    if(anomalyFound)
        cout << "\n[!] Belady's Anomaly DETECTED for this reference string with FCFS.\n";
    else
        cout << "\n[OK] No Belady's Anomaly detected in this range.\n";

    return faults;
}

int lru(vector<int>& ref, int numFrames) {
    vector<int> frames;
    map<int,int> recent_use;
    int faults = 0;
    int n = ref.size();
    vector<vector<int>> history(n);
    vector<char> faultMarks(n, ' ');

    for(int i = 0; i < n; i++) {
        int page = ref[i];
        if(!isPresent(frames, page)) {
            faults++;
            faultMarks[i] = '*';
            if((int)frames.size() < numFrames)
                frames.push_back(page);
            else {
                int lru_page = frames[0];
                for(int f : frames)
                    if(recent_use[f] < recent_use[lru_page])
                        lru_page = f;
                frames.erase(find(frames.begin(), frames.end(), lru_page));
                frames.push_back(page);
            }
        }
        recent_use[page] = i;
        history[i] = frames;
    }

    cout << "\n--- LRU ---\n";
    printHorizontal(ref, history, faultMarks, numFrames);
    cout << "Page Faults = " << faults << "\n";
    return faults;
}

int optimal(vector<int>& ref, int numFrames) {
    vector<int> frames;
    int faults = 0;
    int n = ref.size();
    vector<vector<int>> history(n);
    vector<char> faultMarks(n, ' ');

    for(int i = 0; i < n; i++) {
        int page = ref[i];
        if(!isPresent(frames, page)) {
            faults++;
            faultMarks[i] = '*';
            if((int)frames.size() < numFrames)
                frames.push_back(page);
            else {
                map<int,int> next_use;
                for(int f : frames) {
                    next_use[f] = INT_MAX;
                    for(int j = i+1; j < n; j++)
                        if(ref[j] == f) { next_use[f] = j; break; }
                }
                int victim = frames[0];
                for(int f : frames)
                    if(next_use[f] > next_use[victim])
                        victim = f;
                frames.erase(find(frames.begin(), frames.end(), victim));
                frames.push_back(page);
            }
        }
        history[i] = frames;
    }

    cout << "\n--- OPTIMAL ---\n";
    printHorizontal(ref, history, faultMarks, numFrames);
    cout << "Page Faults = " << faults << "\n";
    return faults;
}

int main() {
    int numFrames, n;

    cout << "Enter number of frames: ";
    cin >> numFrames;
    cout << "Enter length of reference string: ";
    cin >> n;
    vector<int> ref(n);
    cout << "Enter reference string: ";
    for(int i = 0; i < n; i++) cin >> ref[i];

    int f1 = FCFS(ref, numFrames);
    int f2 = lru(ref, numFrames);
    int f3 = optimal(ref, numFrames);

    cout << "\n--- COMPARISON TABLE ---\n";
    cout << "Algorithm\tPage Faults\n";
    cout << "FCFS\t\t" << f1 << "\n";
    cout << "LRU\t\t" << f2 << "\n";
    cout << "Optimal\t\t" << f3 << "\n";

    return 0;
}