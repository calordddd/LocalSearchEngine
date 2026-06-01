#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include "FileScanner.h"
#include "IndexManager.h"
#include "SearchEngine.h"

namespace fs = std::filesystem;

int main() {
    std::cout << "Local Search Engine\n";
    std::cout << "Finding available drives...\n\n";

    std::vector<std::string> drives;
    for (char c = 'A'; c <= 'Z'; ++c) {
        std::string root = std::string(1, c) + ":\\";
        std::error_code ec;
        if (fs::exists(root, ec)) {
            drives.push_back(root);
        }
    }

    std::cout << "Available Drives:\n";
    for (size_t i = 0; i < drives.size(); ++i) {
        std::cout << i + 1 << ". " << drives[i] << "\n";
    }

    std::cout << "\nEnter choice (1-" << drives.size() << ") to scan that drive: ";
    std::string choice;
    std::getline(std::cin, choice);

    std::string dirPath = "C:\\"; // Standard Fallback
    try {
        size_t index = std::stoull(choice);
        if (index > 0 && index <= drives.size()) {
            dirPath = drives[index - 1];
        } else {
            std::cout << "Invalid number. Defaulting to " << dirPath << ".\n";
        }
    } catch (...) {
        if (!choice.empty()) {
            std::cout << "Invalid input. Defaulting to " << dirPath << ".\n";
        }
    }

    std::cout << "\nScanning...\n";

    // 1. Scan the folder recursively
    lse::FileScanner scanner;
    std::vector<std::string> files = scanner.scanDirectory(dirPath);

    if (files.empty()) {
        std::cout << "No files found or invalid directory.\n";
        return 1; // Exit with error state
    }

    // 2. Build the Index
    lse::IndexManager indexManager;
    indexManager.buildIndex(files);

    std::cout << "\nIndexed " << files.size() << " files.\n";

    // 3. Initialize Search Engine
    lse::SearchEngine searchEngine(indexManager);

    // 4. Input Loop
    std::string keyword;
    while (true) {
        std::cout << "\nSearch: \n";
        std::getline(std::cin, keyword);

        if (keyword.empty()) {
            continue;
        }
        
        // Allows exiting out if the user types exit
        if (keyword == "exit" || keyword == "quit") {
            break; 
        }

        std::vector<std::string> results = searchEngine.search(keyword);

        std::cout << "\nResults:\n";
        if (results.empty()) {
            std::cout << "No matches found.\n";
        } else {
            // Cap at a reasonable limit (e.g. 50 files shown if there's millions) so we don't spam terminal
            size_t displayCount = std::min(results.size(), size_t(50));
            
            for (size_t i = 0; i < displayCount; ++i) {
                std::cout << i + 1 << ". " << fs::path(results[i]).filename().string() << "\n";
                std::cout << "   Path: " << results[i] << "\n";
            }

            if (results.size() > displayCount) {
                 std::cout << "\n... and " << (results.size() - displayCount) << " more. Please refine your search.\n";
            }
        }
    }

    return 0;
}
