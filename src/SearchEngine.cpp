#include "SearchEngine.h"
#include <algorithm>
#include <cctype>

namespace lse {

    SearchEngine::SearchEngine(const IndexManager& indexManager)
        : indexManager_(indexManager) {}

    // Helper function to lowercase a string
    static std::string toLowercase(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c) { return std::tolower(c); });
        return s;
    }

    std::vector<std::string> SearchEngine::search(const std::string& keyword) const {
        std::vector<std::string> results;
        if (keyword.empty()) {
            return results;
        }

        std::string lowerKeyword = toLowercase(keyword);
        const auto& index = indexManager_.getIndex();

        // Substring matching on the indexed filenames
        // We iterate through our "index" (Pair of <lowercased_filename, full_file_path>)
        for (const auto& [filename, filepath] : index) {
            if (filename.find(lowerKeyword) != std::string::npos) {
                results.push_back(filepath);
            }
        }

        return results;
    }

}
