/*
 * @lc app=leetcode.cn id=45 lang=cpp
 * @lcpr version=30404
 *
 * [45] 跳跃游戏 II
 */

#include "../common/ListNode.cpp"
#include "../common/TreeNode.cpp"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// @lc code=start
class Solution {
  private:
    vector<int> handle_jump;

  private:
    int fn1(vector<int>& nums) {
        nums.back() = 0;
        for (int i = nums.size() - 2; i >= 0; --i) {
            int min_jump = INT32_MAX;
            for (int j = i + 1;
                 j <= min(static_cast<int>(nums.size()) - 1, i + nums[i]); ++j)
                min_jump = min(min_jump, nums[j]);
            nums[i] = min_jump == INT32_MAX ? INT32_MAX : min_jump + 1;
        }
        return nums[0];
    }

    int fn2(vector<int>& nums) {
        int cur_end = 0, jump_count = 0, farthest = 0;
        for (int i = 0; i <= min(cur_end, static_cast<int>(nums.size()) - 1); ++i) {
            farthest = max(i + nums[i], farthest);
            if (i == cur_end && i != nums.size() - 1) {
                cur_end = farthest;
                ++jump_count;
            }
        }

        return jump_count;
    }

  public:
    int jump(vector<int>& nums) { return fn2(nums); }
};
// @lc code=end

int main() {
    Solution solution;
    vector<int> vec{2, 3, 1, 1, 4};
    solution.jump(vec);
    // your test code here
}

/*
// @lcpr case=start
// [2,3,1,1,4]\n
// @lcpr case=end

// @lcpr case=start
// [2,3,0,1,4]\n
// @lcpr case=end

 */
