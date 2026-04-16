/*
 * @lc app=leetcode.cn id=42 lang=cpp
 *
 * [42] 接雨水
 */

// @lc code=start
class Solution {
public:
    int trap(vector<int>& height) {
        stack<int> stk;
        int ans=0;
        for(int i=0;i<height.size();i++){
            while(!stk.empty() && height[i]>height[stk.top()]){
                int btm=stk.top();
                stk.pop();
                if(stk.empty()){
                    break;
                }
                int h=min(height[i],height[stk.top()])-height[btm];
                int w=i-stk.top()-1;//宽度注意；
                ans+=h*w;







            }
            stk.push(i);
        }
        return ans;
        //找到rightmax leftmax 然后在这当中找最小值 减去height
    }
};
// @lc code=end

 // stack <int> stk;
        // int ans=0;
        // for (int i=0;i<height.size();i++){
        //     while(!stk.empty() && height[i] > height[stk.top()]){ //找到了更大的，可以准备结算了 
        //         int bottom=stk.top();
        //         stk.pop();
        //         if(stk.empty()){
        //             break;
        //         }
        //         int h=min(height[stk.top()],height[i])-height[bottom];
        //         int w=i-stk.top()-1;
        //          ans=ans+(h*w);
                
        //     }
        //     stk.push(i);

        // }
        // return ans;






        

        // rightmax[height.size()-1]=height[height.size()-1];
        // leftmax[0]=height[0];
        // for(int i=1;i<height.size();i++){
        //     leftmax[i]=max(height[i],leftmax[i-1]);
        //     // for(int j=i;j<height.size();j++){
        //     //     rmax=max(rmax,height[j]); 
        //     // }
        //     // rightmax[i]=rmax;
        // }
        // for(int i=height.size()-2;i>=0;i--){
        //     rightmax[i]=max(height[i],rightmax[i+1]);          // lmax=0;
        //     // for(int j=i;j>=0;j--){
        //     //     lmax=max(lmax,height[j]);
        //     // }
        //     // leftmax[i]=lmax;
        // }
        
        // for(int i=0;i<height.size();i++){
        //     ans+=min(rightmax[i],leftmax[i])-height[i];
        // }