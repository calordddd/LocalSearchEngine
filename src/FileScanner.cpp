#include "FileScanner.h"
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

namespace lse {

    std::vector<std::string> FileScanner::scanDirectory(const std::string& directoryPath) {
        std::vector<std::string> files;
        try {
            if (fs::exists(directoryPath) && fs::is_directory(directoryPath)) {
                
                // std::filesystem::directory_options::skip_permission_denied avoids exceptions on protected folders (e.g., hidden Windows folders)
                auto options = fs::directory_options::skip_permission_denied;

                auto it = fs::recursive_directory_iterator(directoryPath, options);
                for (auto end = fs::recursive_directory_iterator(); it != end; ) {
                    std::error_code ec;
                    if (it->is_regular_file(ec)) {
                        files.push_back(it->path().string());
                    }
                    it.increment(ec); // Safely move to the next item
                }
            } else {
                std::cerr << "Path does not exist or is not a directory.\n";
            }
        } catch (const fs::filesystem_error& e) {
            std::cerr << "Filesystem error: " << e.what() << '\n';
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << '\n';
        }
        return files;
    }

}
