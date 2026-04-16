/*
 * @lc app=leetcode.cn id=340 lang=cpp
 *
 * [340] 至多包含 K 个不同字符的最长子串
 */

// @lc code=start
class Solution {
public:
    int lengthOfLongestSubstringKDistinct(string s, int k) {
        int window[128]={0};
        int left=0,right=0;
        int mxlen=0;
        int dinsinct_count=0;
        while(right<s.size()){
            char rc=s[right];
            if(window[rc]==0){
                dinsinct_count++;
            }
            window[rc]++;
            while(dinsinct_count>k){
                char lc=s[left];
                window[lc]--;
                if(window[lc]==0){
                    dinsinct_count--;
                } 
                left++;
            }
            mxlen=max(mxlen,right-left+1);
            right++;
        }
        return mxlen;
    }
};
// @lc code=end

