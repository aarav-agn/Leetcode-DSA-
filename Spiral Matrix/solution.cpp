#include <vector>

class Solution {
public:
    std::vector<int> spiralOrder(const std::vector<std::vector<int>>& matrix) {
        if (matrix.empty() || matrix[0].empty()) return {};

        const int m = static_cast<int>(matrix.size());
        const int n = static_cast<int>(matrix[0].size());

        std::vector<int> result;
        result.reserve(static_cast<std::size_t>(m) * n);

        int top = 0;
        int bottom = m - 1;
        int left = 0;
        int right = n - 1;

        while (top <= bottom && left <= right) {
            // 1. Traverse left to right along the top boundary
            for (int col = left; col <= right; ++col) {
                result.push_back(matrix[top][col]);
            }
            ++top;

            // 2. Traverse top to bottom along the right boundary
            for (int row = top; row <= bottom; ++row) {
                result.push_back(matrix[row][right]);
            }
            --right;

            // 3. Traverse right to left along the bottom boundary (if a row remains)
            if (top <= bottom) {
                for (int col = right; col >= left; --col) {
                    result.push_back(matrix[bottom][col]);
                }
                --bottom;
            }

            // 4. Traverse bottom to top along the left boundary (if a column remains)
            if (left <= right) {
                for (int row = bottom; row >= top; --row) {
                    result.push_back(matrix[row][left]);
                }
                ++left;
            }
        }

        return result;
    }
};