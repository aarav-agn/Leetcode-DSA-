#include <algorithm>
#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> threeSum(std::vector<int>& nums) {
        std::vector<std::vector<int>> result;
        const int n = static_cast<int>(nums.size());
        std::sort(nums.begin(), nums.end());

        for (int i = 0; i < n - 2; ++i) {
            // Since the array is sorted, a positive anchor means no remaining triplet can sum to 0.
            if (nums[i] > 0) break;

            // Skip duplicate values for the first element.
            if (i > 0 && nums[i] == nums[i - 1]) continue;

            int left = i + 1;
            int right = n - 1;

            while (left < right) {
                int sum = nums[i] + nums[left] + nums[right];

                if (sum == 0) {
                    result.push_back({nums[i], nums[left], nums[right]});

                    // Skip consecutive duplicates for the second and third elements.
                    while (left < right && nums[left] == nums[left + 1]) ++left;
                    while (left < right && nums[right] == nums[right - 1]) --right;

                    ++left;
                    --right;
                } else if (sum < 0) {
                    ++left;   // Sum is too small; move toward larger values.
                } else {
                    --right;  // Sum is too large; move toward smaller values.
                }
            }
        }

        return result;
    }
};