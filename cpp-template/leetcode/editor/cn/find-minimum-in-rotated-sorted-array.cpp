/*
 * @lc app=leetcode.cn id=153 lang=cpp
 * @lcpr version=30404
 *
 * [153] 寻找旋转排序数组中的最小值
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
    int fn1(const vector<int>& nums) {
        int i = 0, j = nums.size() - 1;

        for (; i < j;) {
            auto mid = (j - i) / 2 + i;
            if (nums[mid] > nums[j])
                i = mid + 1;
            else
                j = mid;
        }

        return nums[i];
    }

    int findMin(vector<int>& nums) { return fn1(nums); }
};
// @lc code=end

int main() {
    Solution solution;
    // your test code here
}

/*
// @lcpr case=start
// [3,4,5,1,2]\n
// @lcpr case=end

// @lcpr case=start
// [4,5,6,7,0,1,2]\n
// @lcpr case=end

// @lcpr case=start
// [11,13,15,17]\n
// @lcpr case=end

 */
