#include "IndexManager.h"
#include <filesystem>
#include <algorithm>
#include <cctype>

namespace fs = std::filesystem;

namespace lse {

    // Helper function to lowercase a string for case-insensitive matching
    static std::string toLowercase(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c) { return std::tolower(c); });
        return s;
    }

    void IndexManager::buildIndex(const std::vector<std::string>& filePaths) {
        indexedFiles_.clear();
        indexedFiles_.reserve(filePaths.size());

        for (const auto& path : filePaths) {
            try {
                // Extract just the filename (e.g., "resume.pdf") from the full path
                std::string filename = fs::path(path).filename().string();
                std::string lowerFilename = toLowercase(filename);
                
                // Store pair of (lowercased filename, full path)
                indexedFiles_.push_back({lowerFilename, path});
            } catch (...) {
                // Skip files with unparseable paths safely
            }
        }
    }

    const std::vector<std::pair<std::string, std::string>>& IndexManager::getIndex() const {
        return indexedFiles_;
    }

}
