#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <string>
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
    int n = p.size(), time = 0;
    vector<bool> done(n, false);
    vector<Segment> gantt;
    double wt = 0, tat = 0, rt = 0;

    for (int count = 0; count < n; count++) {
        int best = -1;

        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time) {
                if (best == -1 ||
                    (sjf && p[i].burst < p[best].burst) ||
                    (!sjf && p[i].arrival < p[best].arrival) ||
                    (sjf && p[i].burst == p[best].burst &&
                     p[i].arrival < p[best].arrival))
                    best = i;
            }
        }

        if (best == -1) {
            for (int i = 0; i < n; i++)
                if (!done[i] &&
                    (best == -1 || p[i].arrival < p[best].arrival))
                    best = i;
            time = p[best].arrival;
        }

        p[best].start = time;
        time += p[best].burst;
        p[best].finish = time;
        done[best] = true;

        gantt.push_back({p[best].name,
                         p[best].start, p[best].finish});
    }

    cout << "\n" << (sjf ? "SJF" : "FCFS") << "\n";
    cout << "Gantt Chart:\n";

    for (auto g : gantt)
        cout << "| " << g.name << " ";
    cout << "|\n";

    for (auto g : gantt)
        cout << g.start << "\t";
    cout << time << "\n\n";

    cout << "Process  WT  TAT  RT\n";

    for (auto x : p) {
        int t = x.finish - x.arrival;
        int w = t - x.burst;
        int r = x.start - x.arrival;

        wt += w;
        tat += t;
        rt += r;

        cout << x.name << "       "
             << w << "   " << t
             << "   " << r << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "Average WT: " << wt / n << "\n";
    cout << "Average TAT: " << tat / n << "\n";
    cout << "Average RT: " << rt / n << "\n";
}

int main() {
    ifstream file("input.txt");

    if (!file) {
        file.clear();
        file.open("input");
    }

    if (!file) {
        cout << "Cannot open input file!";
        return 1;
    }

    vector<Process> p;
    string line, name;
    int a, b, pr;

    while (getline(file, line)) {
        if (line.empty() || line[0] == '#')
            continue;

        stringstream ss(line);
        if (ss >> name >> a >> b >> pr)
            p.push_back({name, a, b, pr, 0, 0});
    }

    file.close();

    if (p.empty()) {
        cout << "No processes found!";
        return 1;
    }

    simulate(p, false);
    simulate(p, true);

    return 0;
}
