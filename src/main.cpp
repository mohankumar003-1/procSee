
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <iomanip>
#include <stdexcept>

class MemoryMonitor {
private:
    const std::string filePath = "/proc/meminfo";

public:
    void displayMemoryInfo() const {
        std::ifstream file(filePath);

        if (!file.is_open()) {
            throw std::runtime_error(
                "Unable to open /proc/meminfo"
            );
        }

        std::unordered_map<std::string, long long> memory;

        std::string line;

        while (std::getline(file, line)) {
            std::istringstream stream(line);

            std::string key;
            long long value;
            std::string unit;

            if (!(stream >> key >> value)) {
                continue;
            }

            // Remove trailing colon.
            if (!key.empty() && key.back() == ':') {
                key.pop_back();
            }

            memory[key] = value;
        }

        const auto getValue = [&](const std::string& key) {
            auto it = memory.find(key);

            if (it == memory.end()) {
                throw std::runtime_error(
                    "Missing memory field: " + key
                );
            }

            return it->second;
        };

        const long long total = getValue("MemTotal");
        const long long available = getValue("MemAvailable");
        const long long free = getValue("MemFree");

        const long long used = total - available;

        const long long swapTotal = getValue("SwapTotal");
        const long long swapFree = getValue("SwapFree");

        const long long swapUsed = swapTotal - swapFree;

        const double usagePercentage =
            total > 0
                ? (static_cast<double>(used) / total) * 100.0
                : 0.0;

        std::cout << "\n========== ProcWatch ==========\n";

        std::cout << std::fixed << std::setprecision(2);

        std::cout << "\nSYSTEM MEMORY\n";

        std::cout << "Total RAM      : "
                  << total / 1024.0 << " MB\n";

        std::cout << "Used RAM       : "
                  << used / 1024.0 << " MB\n";

        std::cout << "Available RAM  : "
                  << available / 1024.0 << " MB\n";

        std::cout << "Free RAM       : "
                  << free / 1024.0 << " MB\n";

        std::cout << "Memory Usage   : "
                  << usagePercentage << "%\n";

        std::cout << "\nSWAP MEMORY\n";

        std::cout << "Total Swap     : "
                  << swapTotal / 1024.0 << " MB\n";

        std::cout << "Used Swap      : "
                  << swapUsed / 1024.0 << " MB\n";

        std::cout << "Free Swap      : "
                  << swapFree / 1024.0 << " MB\n";

        std::cout << "\n===============================\n";
    }
};

int main() {
    try {
        MemoryMonitor monitor;
        monitor.displayMemoryInfo();
    }
    catch (const std::exception& error) {
        std::cerr << "ProcWatch Error: "
                  << error.what() << '\n';

        return 1;
    }

    return 0;
}

