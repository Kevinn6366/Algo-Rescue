/*
 * @lc app=leetcode.cn id=739 lang=cpp
 *
 * [739] 每日温度
 */

// @lc code=start



class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        vector<int> answer(temperatures.size(), 0);
        stack<int> stk;
        int i;
        for(i=0;i<answer.size();i++){
            while(!stk.empty()&& temperatures[stk.top()]<temperatures[i]){
                int ans=stk.top();
                answer[ans]=i-ans;
                stk.pop();
            }
            stk.push(i);
        }
        return answer;

    }
};
// @lc code=end
    // 暴力法 TLE|
     // vector<int> answer(temperatures.size(), 0);
        // for(int i=0;i<temperatures.size()-1;i++){
        //     int flag=0;
        //     for(int j=i ; j<temperatures.size();j++){
        //         if(temperatures[i]<temperatures[j]){
        //             answer[i]=j-i;
        //             flag=1;
        //             break;
        //         }
        //     }
        //     if(flag==0){
        //         answer[i]=0;
        //     }
        // }
        // // answer[temperatures.length()]=0;//最后一个肯定 是0
        // return answer; 