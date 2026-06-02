#include "IndexManager.h"

#include <filesystem>
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace lse {

    // Helper function for case-insensitive matching
    static std::string toLowercase(std::string s) {
        std::transform(
            s.begin(),
            s.end(),
            s.begin(),
            [](unsigned char c) {
                return static_cast<char>(std::tolower(c));
            }
        );

        return s;
    }

    void IndexManager::buildIndex(
        const std::vector<std::string>& filePaths
    ) {
        indexedFiles_.clear();
        indexedFiles_.reserve(filePaths.size());

        for (const auto& path : filePaths) {
            try {
                // Extract filename
                std::string filename =
                    fs::path(path).filename().string();

                std::string lowerFilename =
                    toLowercase(filename);

                // Read file contents
                std::string content;
                std::ifstream file(path, std::ios::binary);

                if (file.is_open()) {
                    std::stringstream buffer;
                    buffer << file.rdbuf();

                    content =
                        toLowercase(buffer.str());
                }

                // Store indexed data
                indexedFiles_.push_back({
                    lowerFilename,
                    path,
                    content
                });
            }
            catch (...) {
                // Skip unreadable paths/files safely
            }
        }
    }

    const std::vector<IndexedFile>&
    IndexManager::getIndex() const {
        return indexedFiles_;
    }

}