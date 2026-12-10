#include <algorithm>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Solution {
public:
    std::vector<std::vector<std::string>> groupAnagrams(std::vector<std::string>& strs) {
        std::unordered_map<std::string, std::size_t> keyToIndex;
        std::vector<std::vector<std::string>> result;

        for (std::string& s : strs) {
            std::string key = s;
            std::sort(key.begin(), key.end());

            auto [it, inserted] = keyToIndex.emplace(std::move(key), result.size());
            if (inserted) {
                result.emplace_back();
            }
            result[it->second].push_back(std::move(s));
        }

        return result;
    }
};