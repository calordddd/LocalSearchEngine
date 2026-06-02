#pragma once

#include <string>
#include <vector>

namespace lse {

    // Represents a fully indexed file
    struct IndexedFile {
        std::string filename;   // lowercase filename
        std::string fullPath;   // original file path
        std::string content;    // lowercase file content
    };

    class IndexManager {
    public:
        IndexManager() = default;

        // Builds an index from scanned file paths
        void buildIndex(
            const std::vector<std::string>& filePaths
        );

        // Retrieves indexed files
        const std::vector<IndexedFile>&
        getIndex() const;

    private:
        // Stores indexed file data
        std::vector<IndexedFile> indexedFiles_;
    };

}