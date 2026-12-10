#include <algorithm>
#include <vector>

class Solution {
    public:
    bool canJump(const std::vector<int>& nums) {
        int farthest = 0 ;
        const int last = static_cast<int>(nums.size())-1;

        for( int i = 0 ; i<=farthest; ++i){
            farthest=std::max(farthest,i+nums[i]);
            if ( farthest >= last ) return true;
        }
        return false;
    }
};