/*
 * @lc app=leetcode.cn id=33 lang=cpp
 * @lcpr version=30404
 *
 * [33] 搜索旋转排序数组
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
    int findK(const vector<int>& nums) {
        auto size = nums.size();
        if (size == 0)
            return -1;
        int i = 0, j = size - 1;

        for (; i < j;) {
            auto mid = (j - i + 1) / 2 + i;
            if (mid != 0 && mid != size - 1 && nums[mid - 1] < nums[mid] &&
                nums[mid] > nums[mid + 1])
                return mid;
            if (nums[mid] > nums[0])
                i = mid;
            else if (nums[mid] <= nums[size - 1])
                j = mid - 1;
        }
        return i;
    }

    int findTarget(const vector<int>& nums, int target, int k) {
        auto size = nums.size();
        if (size == 0)
            return -1;
        int i = 0, j = size - 1, offset = size - 1 - k;
        for (; i < j;) {
            auto mid = (j - i) / 2 + i;
            auto actual = (mid - offset + size) % size;
            if (nums[actual] == target)
                return actual;
            else if (nums[actual] > target) {
                j = mid - 1;
            } else {
                i = mid + 1;
            }
        }
        auto actual = (i - offset + size) % size;
        return nums[actual] == target ? actual : -1;
    }

    int fn1(const vector<int>& nums, int target) {
        auto k = findK(nums);
        return findTarget(nums, target, k);
    }

    int fn2(const vector<int>& nums, int target) {
        if (nums.size() == 0)
            return -1;
        int i = 0, j = nums.size() - 1;

        for (; i < j;) {
            auto mid = (j - i) / 2 + i;
            if (nums[mid] == target)
                return mid;

            if (nums[mid] >= nums[0]) {
                if (nums[i] <= target && target < nums[mid]) {
                    j = mid - 1;
                } else
                    i = mid + 1;
            } else {
                if (nums[mid] < target && target <= nums[j]) {
                    i = mid + 1;
                } else
                    j = mid - 1;
            }
        }
        return nums[i] == target ? i : -1;
    }

    int search(vector<int>& nums, int target) { return fn2(nums, target); }
};
// @lc code=end

int main() {
    Solution solution;
    // your test code here
}

/*
// @lcpr case=start
// [4,5,6,7,0,1,2]\n0\n
// @lcpr case=end

// @lcpr case=start
// [4,5,6,7,0,1,2]\n3\n
// @lcpr case=end

// @lcpr case=start
// [1]\n0\n
// @lcpr case=end

 */
