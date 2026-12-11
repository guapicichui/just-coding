/*
 * @lc app=leetcode.cn id=84 lang=cpp
 * @lcpr version=30404
 *
 * [84] 柱状图中最大的矩形
 */

#include "../common/ListNode.cpp"
#include "../common/TreeNode.cpp"
#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

// @lc code=start
class Solution {
  public:
    int fn1(vector<int>& heights) {
        int result = 0;
        heights.push_back(0);
        stack<pair<int, int>> st;
        for (int i = 0; i < heights.size(); ++i) {
            while (!st.empty() && heights[i] < st.top().first) {
                auto [height, index] = st.top();
                st.pop();
                auto start = st.empty() ? -1 : st.top().second;
                result = max(result, height * (i - start - 1));
            }
            st.emplace(pair{heights[i], i});
        }

        return result;
    }

    int largestRectangleArea(vector<int>& heights) { return fn1(heights); }
};
// @lc code=end

int main() {
    Solution solution;
    vector<int> vec{0, 1, 0, 1};
    solution.largestRectangleArea(vec);
    // your test code here
}

/*
// @lcpr case=start
// [2,1,5,6,2,3]\n
// @lcpr case=end

// @lcpr case=start
// [2,4]\n
// @lcpr case=end

 */
