/*
 * @lc app=leetcode.cn id=4 lang=cpp
 * @lcpr version=30404
 *
 * [4] 寻找两个正序数组的中位数
 */

#include "../common/ListNode.cpp"
#include "../common/TreeNode.cpp"
#include <iostream>
#include <optional>
#include <string>
#include <vector>

using namespace std;

// @lc code=start
class Solution {
  public:
    double fn1(const vector<int>& nums1, const vector<int>& nums2) {
        auto m = nums1.size(), n = nums2.size();
        int half_num = (m + n + 1) / 2;
        const auto& short_vec = m == min(m, n) ? nums1 : nums2;
        const auto& long_vec = m == min(m, n) ? nums2 : nums1;
        auto short_len = min(m, n);
        auto long_len = m == min(m, n) ? n : m;
        int i = -1, j = short_len - 1;
        auto total_size = m + n;
        auto short_index = -1;
        auto long_index = 0;
        int short_left = 0;
        int short_right = 0;
        int long_left = 0;
        int long_right = 0;
        for (; i <= j;) {
            short_index = (j - i) / 2 + i;
            long_index = half_num - short_index - 1 - 1;

            short_left = short_index == -1 ? INT32_MIN : short_vec[short_index];
            short_right = short_index == short_len - 1 ? INT32_MAX
                                                       : short_vec[short_index + 1];
            long_left = long_index == -1 ? INT32_MIN : long_vec[long_index];
            long_right =
                long_index == long_len - 1 ? INT32_MAX : long_vec[long_index + 1];

            if (short_left <= long_right && long_left <= short_right)
                break;
            if (short_left > long_right)
                j = short_index - 1;
            else if (long_left > short_right)
                i = short_index + 1;
        }

        if (total_size % 2 == 0) {
            return (max(short_left, long_left) + min(short_right, long_right)) / 2.0;
        } else {
            return max(short_left, long_left);
        }
    }

    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        return fn1(nums1, nums2);
    }
};
// @lc code=end

int main() {
    Solution solution;
    // your test code here
}

/*
// @lcpr case=start
// [1,3]\n[2]\n
// @lcpr case=end

// @lcpr case=start
// [1,2]\n[3,4]\n
// @lcpr case=end

 */
