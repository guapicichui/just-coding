/*
 * @lc app=leetcode.cn id=121 lang=cpp
 * @lcpr version=30404
 *
 * [121] 买卖股票的最佳时机
 */

#include "../common/ListNode.cpp"
#include "../common/TreeNode.cpp"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// @lc code=start
class Solution {
  public:
    int fn1(const vector<int>& prices) {
        int min_val = INT32_MAX;
        int result = 0;
        for (auto price : prices) {
            result = max(result, price - min_val);
            min_val = min(min_val, price);
        }
        return result;
    }

    int maxProfit(vector<int>& prices) { return fn1(prices); }
};
// @lc code=end

int main() {
    Solution solution;
    // your test code here
}

/*
// @lcpr case=start
// [7,1,5,3,6,4]\n
// @lcpr case=end

// @lcpr case=start
// [7,6,4,3,1]\n
// @lcpr case=end

 */
