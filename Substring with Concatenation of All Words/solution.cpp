#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

class Solution {
    public:
    std::vector<int> findSubstring(const std::string& s,
    const std::vector<std::string>& words) {
        if(s.empty() || words.empty() || words[0].empty()) return {};

        const int n= static_cast<int>(s.size());
        const int wordCount = static_cast<int>(words.size());
        const int wordLen= static_cast<int>(words[0].size());
        const int totalLen= wordCount*wordLen;
        if ( n<totalLen) return {};

        //assigning each distinct word an integer id and record its required frequency 
        std::unordered_map<std::string_view ,int>wordToId;
        wordToId.reserve(words.size());
        std::vector<int>need;
        need.reserve(words.size());

        for ( const std::string& w : words) {
            auto [it,inserted]= wordToId.emplace(w,static_cast<int>(need.size()));
            if(inserted) {
                need.push_back(1);
            }
            else {
                ++need[it->second];
            }
        }

        //mapping every length L slice of s to its word id ( -1 if absent from words)
        const std::string_view sv(s);
        const int lastStart=n-wordLen;
        std::vector<int> idAt(lastStart+1,-1);
        for ( int i = 0 ; i<= lastStart;++i) {
            if(auto it = wordToId.find(sv.substr(i,wordLen)); it != wordToId.end()) {
                idAt[i]=it->second;
            }
        }

        //runing an independent sliding window for each alignment offset in [0,wordLen-1]
        const int uniqueWords=static_cast<int>(need.size());
        std::vector<int> have(uniqueWords,0);
        std::vector<int> stamp(uniqueWords,0);
        int curStamp=0;
        std::vector<int> result;

        for (int offset = 0 ; offset<wordLen; ++offset ) {
            ++curStamp;
            int left = offset;
            int count = 0 ;

            for ( int right = offset;right <= lastStart; right +=wordLen) {
                const int id = idAt[right];
                if(id == -1) {
                    //invalid word breaks any concat , reset window in O(1)
                    ++curStamp;
                    count=0;
                    left=right+wordLen;
                    continue;
                }
                if(stamp[id] != curStamp) {
                    stamp[id]=curStamp;
                    have[id]=0;
                }
                ++have[id];
                ++count;

                //shrinking from left to right until this word's count no longer exceeds the need[id]
                while (have[id]>need[id]) 
                {
                    const int leftId=idAt[left];
                    --have[leftId];
                    --count;
                    left+=wordLen;
                }

                //every word in [left,right+wordlen] has have [w] <= need[w]
                //so searching wordCount total word gurantees an exact match

                if(count==wordCount) {
                    result.push_back(left);

                    //dropping the leftmost word to continue checking overlapping matches
                    const int leftId= idAt[left];
                    --have[leftId];
                    --count;
                    left+=wordLen;
                }
                
            }
        }
        return result;
    }
};