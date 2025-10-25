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

static mutex g_printMutex;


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

bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    for (int  i = 5; i * i <= n; i = i + 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

void prime_worker(int startRange, int endRange, int threadID) {
    for (int i = startRange; i <= endRange; i++) {
        if (isPrime(i)) {
            lock_guard<mutex> guard(g_printMutex);
            cout << "[" << getTimestamp() << " | Thread " << threadID << "] Prime: " << i << "\n";
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "\n--- Running Variant 1: (A1 + B1) ---\n";
    Config cfg;
    if (!load_config("config.txt", cfg)) {
        cerr << "Failed to load config.txt. Exiting." << endl;
        return 1;
    }

    cout << "[" << getTimestamp() << "] Start (x=" << cfg.x << ", y=" << cfg.y << ")\n\n";
    cout << "[" << getTimestamp() << "] Starting search...\n";

    vector<thread> threads;
    
    int rangePerThread = cfg.y / cfg.x;
    int remainder = cfg.y % cfg.x;
    int startRange = 1;

    for (int i = 0; i < cfg.x; i++) {
        int endRange = startRange + rangePerThread - 1; 
        if (i < remainder) endRange++; 
        if (i == cfg.x - 1) endRange = cfg.y; 
        if (startRange > endRange) startRange = endRange;

        threads.emplace_back(prime_worker, startRange, endRange, i + 1);
        startRange = endRange + 1;
    }

    for (auto& t : threads) t.join();

    cout << "\n[" << getTimestamp() << "] All threads finished.\n";
    cout << "[" << getTimestamp() << "] Finished Variant 1.\n";
    return 0;
}