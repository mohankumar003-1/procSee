#pragma once           
#include <unordered_map>
#include <string>


class MemoryMonitor {

    private : 

        static constexpr const char* filePath = "/proc/meminfo";
        std::unordered_map<std::string, long long> memory;

    public :

        bool updateMemInfo() ;
        void displayMemInfo();

};



