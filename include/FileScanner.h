#pragma once
#include <string>
#include <vector>

namespace lse { // Local Search Engine
    class FileScanner {
    public:
        FileScanner() = default;

        // Recursively scans the directory and returns a list of absolute file paths
        std::vector<std::string> scanDirectory(const std::string& directoryPath);
    };
}
