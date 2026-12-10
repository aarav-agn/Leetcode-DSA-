#include <algorithm>
#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> insert(
        const std::vector<std::vector<int>>& intervals,
        const std::vector<int>& newInterval) {
        std::vector<std::vector<int>> result;
        result.reserve(intervals.size() + 1);

        const std::size_t n = intervals.size();
        std::size_t i = 0;

        int mergedStart = newInterval[0];
        int mergedEnd = newInterval[1];

        // 1. Copy all intervals that end strictly before newInterval starts.
        while (i < n && intervals[i][1] < mergedStart) {
            result.push_back(intervals[i]);
            ++i;
        }

        // 2. Merge all intervals overlapping with [mergedStart, mergedEnd].
        while (i < n && intervals[i][0] <= mergedEnd) {
            mergedStart = std::min(mergedStart, intervals[i][0]);
            mergedEnd = std::max(mergedEnd, intervals[i][1]);
            ++i;
        }
        result.push_back({mergedStart, mergedEnd});

        // 3. Copy all remaining intervals that start strictly after mergedEnd.
        while (i < n) {
            result.push_back(intervals[i]);
            ++i;
        }

        return result;
    }
};