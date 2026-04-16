/*
 * @lc app=leetcode.cn id=3 lang=cpp
 *
 * [3] 无重复字符的最长子串
 */

// @lc code=start
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int left=0,right=0;
        int window[128]={0};
        int max_len=0;
        while(right<s.size()){
            char rc=s[right];
            window[rc]++;
            while(window[rc]>1){
                char lc=s[left];
                window[lc]--;
                left++;
            }
            max_len=max(right-left+1,max_len);
            right++;
        }
        return max_len;
    }
};
// @lc code=end

