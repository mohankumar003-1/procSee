#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <iomanip>
#include <stdexcept>



class MemoryMonitor {

    private : 

        static constexpr const char* filePath = "/proc/meminfo";
        std::unordered_map<std::string, long long> memory;

    public :

        bool updateMemInfo() {
            
            std::ifstream file(filePath);
            if (!file) return false;
            std::string line;
            while(std::getline(file,line)){
                
                std::istringstream stream(line);
                std::string key;
                long long value;

                if(!(stream >> key >> value)) {
                    continue;
                }

                if(!key.empty() && key.back()==':'){
                        key.pop_back();
                }

                this->memory[key] = value;
            }


            return true;

        }


        void displayMemInfo() {

            if(!updateMemInfo()) {
                std::cerr<< "Failure during Updating Memory Info\n";
            }

            const auto getValue = [&](const std::string& key){

                auto it = this->memory.find(key);

                return it->second;

            };

            const long long total = getValue("MemTotal");
            const long long available = getValue("MemAvailable");
            const long long free = getValue("MemFree");
            const long long used = total - available;
            const long long swapTotal = getValue("SwapTotal");
            const long long swapFree = getValue("SwapFree");
            const long long swapUsed = swapTotal - swapFree;
            const double usagePercentage = total > 0 ? (static_cast<double>(used) / total) * 100.0 : 0.0;

            std::cout << "\n========== ProcSee ==========\n";

            std::cout << std::fixed << std::setprecision(2);

            std::cout << "\nSYSTEM MEMORY\n";

            std::cout << "Total RAM      : " << total / 1024.0 << " MB\n";

            std::cout << "Used RAM       : " << used / 1024.0 << " MB\n";

            std::cout << "Available RAM  : " << available / 1024.0 << " MB\n";

            std::cout << "Free RAM       : " << free / 1024.0 << " MB\n";

            std::cout << "Memory Usage   : " << usagePercentage << "%\n";

            std::cout << "\nSWAP MEMORY\n";

            std::cout << "Total Swap     : " << swapTotal / 1024.0 << " MB\n";

            std::cout << "Used Swap      : " << swapUsed / 1024.0 << " MB\n";

            std::cout << "Free Swap      : " << swapFree / 1024.0 << " MB\n";

            std::cout << "\n===============================\n";



        }

};

int main() {

    MemoryMonitor mem;
    mem.displayMemInfo();


}

