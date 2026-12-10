#include "cpu_monitor.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <unistd.h>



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

