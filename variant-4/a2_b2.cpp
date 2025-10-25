#include <iostream>
#include <thread>
#include <fstream>
#include <chrono>
#include <vector>
#include <string>
#include <mutex>
#include <atomic>
#include <cmath>
#include <sstream>
#include <locale>
#include <iomanip>
#include <stdexcept>
#include <algorithm>

using namespace std;

struct Config {
    int x = 16; 
    int y = 65536;
};

static mutex g_resultsMutex;
static vector<int> g_primeResults;
static atomic<bool> g_composite{false};
static atomic<int> g_finished_threads{0};

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (string::npos == first) return str;
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

bool load_config(const string& path, Config& out_cfg) {
    ifstream in(path);
    if (!in) {
        cerr << "Error: Cannot open config file: " << path << "\n";
        return false;
    }

    string line;
    while (getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;

        size_t eqPos = line.find('=');
        if (eqPos == string::npos) continue;

        string k = trim(line.substr(0, eqPos));
        string v = trim(line.substr(eqPos + 1));

        // Check for non-digit characters (allow leading '-')
        if (v.empty() || (v[0] == '-' && v.size() == 1)) {
            cerr << "Error: Invalid value for " << k << ": " << v << "\n";
            return false;
        }
        for (size_t i = (v[0] == '-' ? 1 : 0); i < v.size(); ++i) {
            if (!isdigit(v[i])) {
                cerr << "Error: Invalid value for " << k << ": " << v << "\n";
                return false;
            }
        }

        int val = stoi(v);
        if (val < 0) {
            cerr << "Error: Negative value for " << k << ": " << val << "\n";
            return false;
        }

        if (k == "x") out_cfg.x = val;
        else if (k == "y") out_cfg.y = val;
    }

    return true;
}

string getTimestamp() {
    auto now = chrono::system_clock::now();
    auto ms = chrono::duration_cast<chrono::milliseconds>(now.time_since_epoch()) % 1000;
    time_t t = chrono::system_clock::to_time_t(now);

    tm localTime;
#ifdef _WIN32
    localtime_s(&localTime, &t);
#else
    localtime_r(&t, &localTime);
#endif
    stringstream ss;
    ss << put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    ss << '.' << setfill('0') << setw(3) << ms.count();

    return ss.str();
}

void checkDivisors(int n, int start, int end, int tid, int numThreads) {
    if (g_composite.load()) {
        g_finished_threads.fetch_add(1);
        return;
    }

    for (int i = start; i <= end; i++) {
        if (g_composite.load()) break; 
        if (n % i == 0) {
            g_composite = true;
            break; 
        }
    }

    if (g_finished_threads.fetch_add(1) + 1 == numThreads) {
        if (!g_composite.load()) {
            lock_guard<mutex> lock(g_resultsMutex);
            g_primeResults.push_back(n);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "\n--- Running Variant 4: (A2 + B2) ---\n";
    Config cfg;
    if (!load_config("config.txt", cfg)) {
        cerr << "Failed to load config.txt. Exiting." << endl;
        return 1;
    }

    cout << "[" << getTimestamp() << "] Start (x=" << cfg.x << ", y=" << cfg.y << ")\n\n";
    cout << "[" << getTimestamp() << "] Starting search...\n";

    for (int n = 2; n <= cfg.y; n++) { 

        if (n == 2) {
            lock_guard<mutex> lock(g_resultsMutex);
            g_primeResults.push_back(n);
            continue;
        }
        
        g_composite = false;
        g_finished_threads = 0; 
        
        int limit = static_cast<int>(sqrt(n));
        vector<thread> threads;
        
        int rangeSize = (limit - 1) / cfg.x + 1;

        for (int i = 0; i < cfg.x; i++) {
            int start = 2 + i * rangeSize;
            int end = min(start + rangeSize - 1, limit);
            
            if (start > limit) {
                g_finished_threads.fetch_add(1);
                continue;
            }
            
            threads.emplace_back(checkDivisors, n, start, end, i, cfg.x);
        }

        for (auto& t : threads) {
            t.join();
        }
    }

    cout << "\n[" << getTimestamp() << "] All checks finished. Printing results:\n\n";

    cout << "Prime: ";
    for (size_t i = 0; i < g_primeResults.size(); ++i) {
        cout << g_primeResults[i];
        if (i < g_primeResults.size() - 1) {
            cout << " ";
        }

        if ((i + 1) % 15 == 0 && i < g_primeResults.size() - 1) {
            cout << "\n       ";
        }
    }
    cout << "\n";

    cout << "\n[" << getTimestamp() << "] All checks finished.\n";
    return 0;
}

