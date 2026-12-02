
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Process {
    string name;
    int arrival, burst, priority;
    int start, finish;
};

struct Segment {
    string name;
    int start, finish;
};

void simulate(vector<Process> p, bool sjf) {
    int n = static_cast<int>(p.size());
    int time = 0;
    vector<bool> done(n, false);
    vector<Segment> gantt;
    double wtSum = 0.0, tatSum = 0.0, rtSum = 0.0;

    for (int count = 0; count < n; count++) {
        int best = -1;

        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time) {
                if (best == -1 ||
                    (sjf && p[i].burst < p[best].burst) ||
                    (!sjf && p[i].arrival < p[best].arrival) ||
                    (sjf && p[i].burst == p[best].burst &&
                     p[i].arrival < p[best].arrival)) {
                    best = i;
                }
            }
        }

        if (best == -1) {
            int earliest = -1;
            for (int i = 0; i < n; i++) {
                if (!done[i] &&
                    (earliest == -1 ||
                     p[i].arrival < p[earliest].arrival)) {
                    earliest = i;
                }
            }
            best = earliest;
            time = p[best].arrival;
        }

        p[best].start = time;
        time += p[best].burst;
        p[best].finish = time;
        done[best] = true;

        gantt.push_back({
            p[best].name, p[best].start, p[best].finish
        });
    }

    cout << "\n" << (sjf ? "SJF" : "FCFS") << "\n";
    cout << "Gantt Chart:\n";

    for (const auto& g : gantt)
        cout << "| " << g.name << " ";
    cout << "|\n";

    for (const auto& g : gantt)
        cout << g.start << "\t";
    cout << time << "\n\n";

    cout << "Process WT TAT RT\n";

    for (const auto& x : p) {
        int tat = x.finish - x.arrival;
        int wt = tat - x.burst;
        int rt = x.start - x.arrival;

        wtSum += wt;
        tatSum += tat;
        rtSum += rt;

        cout << x.name << " "
             << wt << " "
             << tat << " "
             << rt << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "Average WT: " << wtSum / n << "\n";
    cout << "Average TAT: " << tatSum / n << "\n";
    cout << "Average RT: " << rtSum / n << "\n";
}

int main() {
    ifstream file("input.txt");

    if (!file) {
        cout << "Cannot open input.txt\n";
        return 1;
    }

    vector<Process> p;
    string line, name;
    int arrival, burst, priority;

    while (getline(file, line)) {
        if (line.empty() || line[0] == '#')
            continue;

        stringstream ss(line);

        if (ss >> name >> arrival >> burst >> priority) {
            p.push_back({name, arrival, burst, priority, 0, 0});
        }
    }

    file.close();

    if (p.empty()) {
        cout << "No processes found!\n";
        return 1;
    }

    simulate(p, false);
    simulate(p, true);

    return 0;
}
