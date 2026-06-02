#include "SearchEngine.h"

#include <algorithm>
#include <cctype>

namespace lse {

    SearchEngine::SearchEngine(
        const IndexManager& indexManager
    )
        : indexManager_(indexManager) {}

    // Helper function to lowercase a string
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

    std::vector<std::string>
    SearchEngine::search(
        const std::string& keyword
    ) const {
        std::vector<std::string> results;

        if (keyword.empty()) {
            return results;
        }

        std::string lowerKeyword =
            toLowercase(keyword);

        const auto& index =
            indexManager_.getIndex();

        // Search filename + file content
        for (const auto& file : index) {

            bool filenameMatch =
                file.filename.find(lowerKeyword)
                != std::string::npos;

            bool contentMatch =
                file.content.find(lowerKeyword)
                != std::string::npos;

            if (filenameMatch || contentMatch) {
                results.push_back(file.fullPath);
            }
        }

        return results;
    }

}