#pragma once
#include <string>
#include <vector>

namespace lse {
    class IndexManager {
    public:
        IndexManager() = default;

        // Builds an index mapping from the scanned file paths
        void buildIndex(const std::vector<std::string>& filePaths);

        // Retrieves the built index (Pair of <lowercased_filename, full_file_path>)
        const std::vector<std::pair<std::string, std::string>>& getIndex() const;

    private:
        std::vector<std::pair<std::string, std::string>> indexedFiles_;
    };
}
