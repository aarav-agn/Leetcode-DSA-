#include <bit>
#include <string>
#include <vector>

class Solution {
    void backtrack(int row,
                   int n,
                   unsigned int fullMask,
                   unsigned int cols,
                   unsigned int diag1,
                   unsigned int diag2,
                   std::vector<int>& queenCol,
                   std::vector<std::vector<std::string>>& result) {
        if (row == n) {
            std::vector<std::string> board(n, std::string(n, '.'));
            for (int r = 0; r < n; ++r) {
                board[r][queenCol[r]] = 'Q';
            }
            result.push_back(std::move(board));
            return;
        }

        // Bits set to 1 represent columns safe to place a queen in this row.
        unsigned int available = fullMask & ~(cols | diag1 | diag2);

        while (available) {
            // Isolate the lowest set bit (next valid column).
            unsigned int bit = available & (~available + 1u);
            available ^= bit;

            queenCol[row] = std::countr_zero(bit);

            backtrack(row + 1,
                      n,
                      fullMask,
                      cols | bit,
                      ((diag1 | bit) << 1u) & fullMask,  // Shifts attacks right by 1 col
                      (diag2 | bit) >> 1u,               // Shifts attacks left by 1 col
                      queenCol,
                      result);
        }
    }

public:
    std::vector<std::vector<std::string>> solveNQueens(int n) {
        std::vector<std::vector<std::string>> result;
        std::vector<int> queenCol(n);
        const unsigned int fullMask = (1u << n) - 1u;

        backtrack(0, n, fullMask, 0u, 0u, 0u, queenCol, result);
        return result;
    }
};