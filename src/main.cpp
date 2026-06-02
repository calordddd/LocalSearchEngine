#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include "FileScanner.h"
#include "IndexManager.h"
#include "SearchEngine.h"

#ifdef _WIN32
#include <windows.h>
#endif
#ifdef _WIN32
    // Enable ANSI colors for Windows Console
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | 0x0004); // ENABLE_VIRTUAL_TERMINAL_PROCESSING
#endif

    std::cout << CYAN << BOLD << "=========================================\n" << RESET;
    std::cout << CYAN << BOLD << "          LOCAL SEARCH ENGINE            \n" << RESET;
    std::cout << CYAN << BOLD << "=========================================\n\n" << RESET;

    std::cout << YELLOW << "[*] Finding available drives...\n\n" << RESET

const std::string RESET   = "\033[0m";
const std::string BOLD    = "\033[1m";
const std::string RED     = "\033[1;31m";
const std::string GREEN   = "\033[1;32m";
const std::string YELLOW  = "\033[1;33m";
const std::string CYAN    = "\033[1;36m";
const std::string MAGENTA = "\033[1;35m";

int main() {
    std::cout << "Local Search Engine\n";
    std::cout << GREEN << BOLD << "Available Drives:\n" << RESET;
    for (size_t i = 0; i < drives.size(); ++i) {
        std::cout << GREEN << " [" << i + 1 << "] " << RESET << drives[i] << "\n";
    }

    std::cout << YELLOW << "\nEnter choice (1-" << drives.size() << ") to scan that drive: " << RESET
        if (fs::exists(root, ec)) {
            drives.push_back(root);
        }
    }

    std::cout << "Available Drives:\n";
    for (size_t i = 0; i < drives.size(); ++i) {
        std::cout << i + 1 << ". " << drives[i] << "\n";
    }
RED << "[!] Invalid number. Defaulting to " << dirPath << ".\n" << RESET;
        }
    } catch (...) {
        if (!choice.empty()) {
            std::cout << RED << "[!] Invalid input. Defaulting to " << dirPath << ".\n" << RESET;
        }
    }

    std::cout << CYAN << "\n[~] Scanning " << dirPath << " Please wait...\n" << RESETdrives.size()) {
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
        std::cout << RED << "[-] No files found or invalid directory.\n" << RESET;
        return 1; // Exit with error state
    }

    // 2. Build the Index
    lse::IndexManager indexManager;
    indexManager.buildIndex(files);

    std::cout << GREEN << "[+] Indexed " << BOLD << files.size() << RESET << GREEN << " files.\n" << RESET;

    // 3. Initialize Search Engine
    lse::SearchEngine searchEngine(indexManager);

    // 4. Input Loop
    std::string keyword;
    while (true) {
        std::cout << YELLOW << BOLD << "\nSearch (type 'exit' to quit) > " << RESET;
        std::getline(std::cin, keyword);

        if (keyword.empty()) {
            continue;
        }
        
        // Allows exiting out if the user types exit
        if (keyword == "exit" || keyword == "quit") {
            std::cout << CYAN << "Goodbye!\n" << RESET;
            break; 
        }

        std::vector<std::string> results = searchEngine.search(keyword);

        std::cout << MAGENTA << BOLD << "\n--- Results ---\n" << RESET;
        if (results.empty()) {
            std::cout << RED << "No matches found.\n" << RESET;
        } else {
            // Cap at a reasonable limit (e.g. 50 files shown if there's millions) so we don't spam terminal
            size_t displayCount = std::min(results.size(), size_t(50));
            
            for (size_t i = 0; i < displayCount; ++i) {
                std::cout << GREEN << " [" << i + 1 << "] " << RESET << BOLD << fs::path(results[i]).filename().string() << RESET << "\n";
                std::cout << "     " << CYAN << results[i] << RESET << "\n";
            }

            if (results.size() > displayCount) {
                 std::cout << YELLOW << "\n... and " << (results.size() - displayCount) << " more. Please refine your search.\n" << RESET;
            }
        }
    }

    return 0;
}
