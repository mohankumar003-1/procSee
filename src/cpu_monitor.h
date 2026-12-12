#pragma once           
#include <map>
#include <string>

struct SystemStats {
    long long intr = 0, ctxt = 0, btime = 0, processes = 0,
              procs_running = 0, procs_blocked = 0, softirq_total = 0;
};

struct CpuStats {
    long long user = 0, nice = 0, system = 0, idle = 0, iowait = 0,
              irq = 0, softirq = 0, steal = 0, guest = 0, guest_nice = 0;
};

class cpuMonitor {
private:
    static constexpr const char* filePath = "/proc/stat";
    std::map<std::string, CpuStats> cpuStatsMap;
    SystemStats sys;

public:
    static long long clkTck();
    void printCpuStats() const;
    bool parseCpu();
    void calculateCpuUtilization(CpuStats prev, CpuStats curr);
    void getCpuUtilization() ;
};
