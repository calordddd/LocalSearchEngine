#pragma once
#include "IndexManager.h"
#include <string>
#include <vector>

namespace lse {
    class SearchEngine {
    public:
        explicit SearchEngine(const IndexManager& indexManager);

        // Searches the indexed files for a keyword and returns matching file paths
        std::vector<std::string> search(const std::string& keyword) const;

    private:
        const IndexManager& indexManager_;
    };
}
