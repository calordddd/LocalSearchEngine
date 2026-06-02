#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <algorithm>

#include "FileScanner.h"
#include "IndexManager.h"
#include "SearchEngine.h"

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace fs = std::filesystem;

const std::string RESET   = "\033[0m";
const std::string BOLD    = "\033[1m";
const std::string RED     = "\033[1;31m";
const std::string GREEN   = "\033[1;32m";
const std::string YELLOW  = "\033[1;33m";
const std::string CYAN    = "\033[1;36m";
const std::string MAGENTA = "\033[1;35m";

int main() {
#ifdef _WIN32
    // Enable ANSI colors for Windows Console
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;

        if (GetConsoleMode(hOut, &dwMode)) {
            SetConsoleMode(
                hOut,
                dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
            );
        }
    }
#endif

    std::cout << CYAN << BOLD
              << "=========================================\n"
              << "          LOCAL SEARCH ENGINE            \n"
              << "=========================================\n\n"
              << RESET;

    std::cout << YELLOW
              << "[*] Finding available drives...\n\n"
              << RESET;

    std::vector<std::string> drives;

    for (char c = 'A'; c <= 'Z'; ++c) {
        std::string root = std::string(1, c) + ":\\";

        std::error_code ec;
        if (fs::exists(root, ec)) {
            drives.push_back(root);
        }
    }

    if (drives.empty()) {
        std::cout << RED
                  << "[-] No accessible drives found.\n"
                  << RESET;
        return 1;
    }

    std::cout << GREEN << BOLD
              << "Available Drives:\n"
              << RESET;

    for (size_t i = 0; i < drives.size(); ++i) {
        std::cout << GREEN
                  << " [" << i + 1 << "] "
                  << RESET
                  << drives[i]
                  << '\n';
    }

    std::cout << YELLOW
              << "\nEnter choice (1-"
              << drives.size()
              << ") to scan that drive: "
              << RESET;

    std::string choice;
    std::getline(std::cin, choice);

    // Default fallback
    std::string dirPath = "C:\\";

    try {
        size_t index = std::stoull(choice);

        if (index > 0 && index <= drives.size()) {
            dirPath = drives[index - 1];
        } else {
            std::cout << RED
                      << "[!] Invalid number. Defaulting to "
                      << dirPath
                      << ".\n"
                      << RESET;
        }
    }
    catch (...) {
        if (!choice.empty()) {
            std::cout << RED
                      << "[!] Invalid input. Defaulting to "
                      << dirPath
                      << ".\n"
                      << RESET;
        }
    }

    std::cout << CYAN
              << "\n[~] Scanning "
              << dirPath
              << " Please wait...\n"
              << RESET;

    // 1. Scan the folder recursively
    lse::FileScanner scanner;
    std::vector<std::string> files =
        scanner.scanDirectory(dirPath);

    if (files.empty()) {
        std::cout << RED
                  << "[-] No files found or invalid directory.\n"
                  << RESET;
        return 1;
    }

    // 2. Build the index
    lse::IndexManager indexManager;
    indexManager.buildIndex(files);

    std::cout << GREEN
              << "[+] Indexed "
              << BOLD
              << files.size()
              << RESET
              << GREEN
              << " files.\n"
              << RESET;

    // 3. Initialize search engine
    lse::SearchEngine searchEngine(indexManager);

    // 4. Search loop
    std::string keyword;

    while (true) {
        std::cout << YELLOW
                  << BOLD
                  << "\nSearch (type 'exit' to quit) > "
                  << RESET;

        std::getline(std::cin, keyword);

        if (keyword.empty()) {
            continue;
        }

        // Exit command
        if (keyword == "exit" || keyword == "quit") {
            std::cout << CYAN
                      << "Goodbye!\n"
                      << RESET;
            break;
        }

        std::vector<std::string> results =
            searchEngine.search(keyword);

        std::cout << MAGENTA
                  << BOLD
                  << "\n--- Results ---\n"
                  << RESET;

        if (results.empty()) {
            std::cout << RED
                      << "No matches found.\n"
                      << RESET;
        } else {
            // Limit displayed results to avoid terminal spam
            size_t displayCount =
                std::min(results.size(), static_cast<size_t>(50));

            for (size_t i = 0; i < displayCount; ++i) {
                std::cout << GREEN
                          << " [" << i + 1 << "] "
                          << RESET
                          << BOLD
                          << fs::path(results[i]).filename().string()
                          << RESET
                          << '\n';

                std::cout << "     "
                          << CYAN
                          << results[i]
                          << RESET
                          << '\n';
            }

            if (results.size() > displayCount) {
                std::cout << YELLOW
                          << "\n... and "
                          << (results.size() - displayCount)
                          << " more. Please refine your search.\n"
                          << RESET;
            }
        }
    }

    return 0;
}