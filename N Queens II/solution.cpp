class Solution {
    int backtrack(unsigned int fullMask,
                  unsigned int cols,
                  unsigned int diag1,
                  unsigned int diag2) {
        if (cols == fullMask) return 1;

        int count = 0;
        // 1-bits mark safe columns in the current row.
        unsigned int available = fullMask & ~(cols | diag1 | diag2);

        while (available) {
            // Isolate and clear the lowest set bit.
            unsigned int bit = available & (~available + 1u);
            available ^= bit;

            count += backtrack(fullMask,
                               cols | bit,
                               ((diag1 | bit) << 1u) & fullMask,
                               (diag2 | bit) >> 1u);
        }

        return count;
    }

public:
    int totalNQueens(int n) {
        const unsigned int fullMask = (1u << n) - 1u;
        return backtrack(fullMask, 0u, 0u, 0u);
    }
};