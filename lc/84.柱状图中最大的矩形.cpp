/*
 * @lc app=leetcode.cn id=84 lang=cpp
 *
 * [84] 柱状图中最大的矩形
 */

// @lc code=start
class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        vector<int> leftmin(heights.size());
        vector<int> rightmin(heights.size());
        leftmin[0]=-1;//找到左边第一个比自己矮的
        int n = heights.size();
       
        for(int i=1;i<heights.size();i++){
            int t=i-1;
          while(t>=0 && heights[t]>=heights[i]){
             t=leftmin[t];
          }
          leftmin[i]=t;
        }
        rightmin[n - 1] = n; 
    for (int i = n - 2; i >= 0; i--) {
        int t = i + 1;
   
    while (t < n && heights[t] >= heights[i]) {
        t = rightmin[t]; 
    }
    rightmin[i] = t;
}
       
        int res=0;
        for(int i=0;i<leftmin.size();i++){
            int ans=heights[i]*(rightmin[i]-leftmin[i]-1);
            res=max(ans,res);
        }
        return res;


    }
};
// @lc code=end

