#include "cpu_monitor.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <unistd.h>
#include <chrono>
#include <thread>



long long cpuMonitor::clkTck() {
    static const long long v = sysconf(_SC_CLK_TCK);
    return v;
}

void cpuMonitor::printCpuStats() const {
    for (const auto& [name, s] : cpuStatsMap) {
        std::cout << "CPU: " << name << "\n"
                << "User: " << s.user << "\n"
                << "Nice: " << s.nice << "\n"
                << "System: " << s.system << "\n"
                << "Idle: " << s.idle << "\n"
                << "IOWait: " << s.iowait << "\n"
                << "IRQ: " << s.irq << "\n"
                << "SoftIRQ: " << s.softirq << "\n"
                << "Steal: " << s.steal << "\n"
                << "Guest: " << s.guest << "\n"
                << "Guest Nice: " << s.guest_nice << "\n\n";
    }
    std::cout << "Interrupts: " << sys.intr << "\n"
            << "Context switches: " << sys.ctxt << "\n"
            << "Boot time: " << sys.btime << "\n"
            << "Processes created: " << sys.processes << "\n"
            << "Running: " << sys.procs_running << "\n"
            << "Blocked: " << sys.procs_blocked << "\n"
            << "SoftIRQs: " << sys.softirq_total << "\n";
}



bool cpuMonitor::parseCpu() {
    std::ifstream file(filePath);
    if (!file) return false;

    cpuStatsMap.clear();
    sys = SystemStats{};
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream stream(line);
        std::string key;
        stream >> key;

        if (key.compare(0, 3, "cpu") == 0) {
            CpuStats s;
            stream >> s.user >> s.nice >> s.system >> s.idle
                >> s.iowait >> s.irq >> s.softirq >> s.steal
                >> s.guest >> s.guest_nice;
            cpuStatsMap[key] = s;
        }
        else if (key == "intr")          stream >> sys.intr;
        else if (key == "ctxt")          stream >> sys.ctxt;
        else if (key == "btime")         stream >> sys.btime;
        else if (key == "processes")     stream >> sys.processes;
        else if (key == "procs_running") stream >> sys.procs_running;
        else if (key == "procs_blocked") stream >> sys.procs_blocked;
        else if (key == "softirq")       stream >> sys.softirq_total;
    }
    return true;
}


void cpuMonitor::calculateCpuUtilization(CpuStats prev, CpuStats curr) {
    long long prevIdle = prev.idle + prev.iowait;
    long long currIdle = curr.idle + curr.iowait;

    long long prevNonIdle = prev.user + prev.nice + prev.system + prev.irq + prev.softirq + prev.steal;
    long long currNonIdle = curr.user + curr.nice + curr.system + curr.irq + curr.softirq + curr.steal;

    long long prevTotal = prevIdle + prevNonIdle;
    long long currTotal = currIdle + currNonIdle;

    long long totald = currTotal - prevTotal;
    long long idled = currIdle - prevIdle;

    double cpuPercentage = (totald - idled) * 100.0 / totald;

    std::cout << "CPU Utilization: " << cpuPercentage << "%\n";
}

void cpuMonitor::getCpuUtilization() {

    
    if (cpuStatsMap.empty()) {
        std::cerr << "No CPU stats available. Please parse CPU stats first.\n";
        return;
    }

    CpuStats prevStats = cpuStatsMap.at("cpu");
    std::this_thread::sleep_for(std::chrono::seconds(1));
    parseCpu();
    CpuStats currStats = cpuStatsMap.at("cpu");

    calculateCpuUtilization(prevStats, currStats);


}

