/*
 * @lc app=leetcode.cn id=20 lang=cpp
 *
 * [20] 有效的括号
 */

// @lc code=start
class Solution {
public:
    bool isValid(string s) {
        stack<char> st;
        for(int i=0;i<s.length();i++){
           char c=s[i];
           if(c=='(' || c=='{' || c== '['){
            st.push(c);
           }
           else{
            if(st.empty()){
                return false;
            }
            if(st.top() == '(' && c==')') {
                st.pop();
            }
            else if(st.top() == '{' && c=='}'){
                st.pop();
            }
            else if (st.top() == '[' && c==']'){
                st.pop();
            }
            else{
                return false;
            }
           }
        }
       return st.empty();
    }
};
// @lc code=end

