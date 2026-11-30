/*
 * @lc app=leetcode.cn id=34 lang=cpp
 * @lcpr version=30404
 *
 * [34] 在排序数组中查找元素的第一个和最后一个位置
 */

#include "../common/ListNode.cpp"
#include "../common/TreeNode.cpp"
#include <vector>

using namespace std;

// @lc code=start
class Solution {
  public:
    int firstIndex(const vector<int>& nums, int target) {
        if (nums.size() == 0)
            return -1;
        int i = 0, j = nums.size() - 1;
        if (nums[i] > target)
            return -1;
        if (nums[j] < target)
            return -1;

        for (; i < j;) {
            auto mid = (j - i) / 2 + i;
            if (nums[mid] == target)
                j = mid;
            else if (nums[mid] < target)
                i = mid + 1;
            else
                j = mid - 1;
        }
        return nums[i] == target ? i : -1;
    }

    int lastIndex(const vector<int>& nums, int target) {
        if (nums.size() == 0)
            return -1;
        int i = 0, j = nums.size() - 1;
        if (nums[i] > target)
            return -1;
        if (nums[j] < target)
            return -1;

        for (; i < j;) {
            auto mid = (j - i + 1) / 2 + i;
            if (nums[mid] == target)
                i = mid;
            else if (nums[mid] < target)
                i = mid + 1;
            else if (nums[mid] > target)
                j = mid - 1;
        }
        return nums[i] == target ? i : -1;
    }

    vector<int> fn1(const vector<int>& nums, int target) {
        vector<int> result;
        result.push_back(firstIndex(nums, target));
        result.push_back(lastIndex(nums, target));
        return result;
    }

    vector<int> searchRange(vector<int>& nums, int target) {
        return fn1(nums, target);
    }
};
// @lc code=end

int main() {
    Solution solution;
    vector<int> vec{5, 7, 7, 8, 8, 10};
    solution.searchRange(vec, 6);

    // your test code here
}

/*
// @lcpr case=start
// [5,7,7,8,8,10]\n8\n
// @lcpr case=end

// @lcpr case=start
// [5,7,7,8,8,10]\n6\n
// @lcpr case=end

// @lcpr case=start
// []\n0\n
// @lcpr case=end

 */
