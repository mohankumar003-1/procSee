#include "cpu_monitor.h"
#include "memory_monitor.h"

int main() {
    cpuMonitor m;
    m.parseCpu();
    m.printCpuStats();


    MemoryMonitor mem;
    mem.displayMemInfo();


    m.getCpuUtilization();
}
