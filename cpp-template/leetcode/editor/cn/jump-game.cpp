/*
 * @lc app=leetcode.cn id=55 lang=cpp
 * @lcpr version=30404
 *
 * [55] 跳跃游戏
 */

#include "../common/ListNode.cpp"
#include "../common/TreeNode.cpp"
#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

// nums = [2,3,1,1,4]
// @lc code=start
class Solution {
  private:
    vector<int> path;

    bool dfs(const vector<int>& nums, int idx) {
        if (idx == nums.size() - 1)
            return true;
        if (nums[idx] == 0)
            return false;
        for (int i = idx + 1;
             i < min(static_cast<int>(nums.size()), idx + nums[idx] + 1); ++i) {
            if (path[i] == 0)
                path[i] = dfs(nums, i) ? 1 : -1;

            if (path[i] == 1)
                return true;
        }
        return false;
    }

    bool fn1(const vector<int>& nums) {
        path.resize(nums.size());
        return dfs(nums, 0);
    }

    bool fn2(const vector<int>& nums) {
        int n = nums.size();
        vector<int> reach_status(n, 0);
        vector<int> status_suffix(n, 0);

        reach_status[n - 1] = 1;

        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] != 0) {
                int jump_start = i + 1;
                int jump_end = min(i + nums[i], n - 1);

                reach_status[i] = status_suffix[jump_start] -
                                      status_suffix[jump_end] +
                                      reach_status[jump_start] >=
                                  1;
            }

            status_suffix[i] = status_suffix[i + 1] + reach_status[i + 1];
        }

        return reach_status[0];
    }

    bool fn3(const vector<int>& nums) {
        int nearest_reach_index = nums.size() - 1;
        for (int i = nums.size() - 1; i >= 0; --i) {
            if ((i + nums[i]) >= nearest_reach_index)
                nearest_reach_index = i;
        }
        return nearest_reach_index == 0;
    }

  public:
    bool canJump(vector<int>& nums) { return fn3(nums); }
};
// @lc code=end

int main() {
    Solution solution;
    vector<int> vec{3, 0, 8, 2, 0, 0, 1};
    solution.canJump(vec);
    // your test code here
}

/*
// @lcpr case=start
// [2,3,1,1,4]\n
// @lcpr case=end

// @lcpr case=start
// [3,2,1,0,4]\n
// @lcpr case=end

 */
