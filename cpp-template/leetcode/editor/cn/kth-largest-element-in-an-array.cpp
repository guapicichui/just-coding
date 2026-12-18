/*
 * @lc app=leetcode.cn id=215 lang=cpp
 * @lcpr version=30404
 *
 * [215] 数组中的第K个最大元素
 */

#include "../common/ListNode.cpp"
#include "../common/TreeNode.cpp"
#include <algorithm>
#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

// @lc code=start
class Solution {
  private:
    int selectPivot(vector<int>& nums, int start, int end) {
        if (end - start <= 5) {
            sort(nums.begin(), nums.end());
            auto median = (end - start - 1) / 2 + start;
            return nums[median];
        }
        // grouping and sort
        int group_id = 0;
        for (int i = start; i < end; i += 5) {
            auto sort_begin = nums.begin() + i;
            auto sort_end = nums.begin() + min(i + 5, end);
            sort(sort_begin, sort_end);
            // moving medians new arr
            auto a = start + group_id++;
            auto b = (min(i + 5, end) - i - 1) / 2 + i;
            swap(nums[a], nums[b]);
        }
        return selectPivot(nums, start, start + group_id);
    }

    int selectPivot2(vector<int>& nums, int start, int end) {
        while (end - start > 5) {
            // grouping and sort
            int group_id = 0;
            for (int i = start; i < end; i += 5) {
                auto sort_begin = nums.begin() + i;
                auto sort_end = nums.begin() + min(i + 5, end);
                sort(sort_begin, sort_end);
                // moving medians new arr
                auto a = start + group_id++;
                auto b = (min(i + 5, end) - i - 1) / 2 + i;
                swap(nums[a], nums[b]);
            }
            // update new arr
            end = start + group_id;
        }
        sort(nums.begin() + start, nums.begin() + end);
        auto median = (end - start - 1) / 2 + start;
        return nums[median];
    }

    int fn1(vector<int>& nums, int large_n) {
        int start = 0, end = nums.size();
        while (end - start > 1) {
            int i = start, k = start, j = end;
            auto pivot = nums[(end - start - 1) / 2 + start];
            for (; k < j;) {
                if (nums[k] < pivot) {
                    swap(nums[i++], nums[k++]);
                } else if (nums[k] == pivot)
                    ++k;
                else
                    swap(nums[--j], nums[k]);
            }
            // [start, i), [i, k), [j, end) k == j
            auto large_num = end - j, equal_num = k - i;
            if (large_n <= large_num)
                start = j;
            else if (large_n <= large_num + equal_num)
                return pivot;
            else if (large_n > large_num + equal_num) {
                end = i;
                large_n = large_n - large_num - equal_num;
            }
        }
        return nums[start];
    }

    int fn2(vector<int>& nums, int large_n) {
        int start = 0, end = nums.size();
        while (end - start > 1) {
            int i = start, k = start, j = end;
            auto pivot = selectPivot2(nums, start, end);
            for (; k < j;) {
                if (nums[k] < pivot) {
                    swap(nums[i++], nums[k++]);
                } else if (nums[k] == pivot)
                    ++k;
                else
                    swap(nums[--j], nums[k]);
            }
            // [start, i), [i, k), [j, end) k == j
            auto large_num = end - j, equal_num = k - i;
            if (large_n <= large_num)
                start = j;
            else if (large_n <= large_num + equal_num)
                return pivot;
            else if (large_n > large_num + equal_num) {
                end = i;
                large_n = large_n - large_num - equal_num;
            }
        }
        return nums[start];
    }

    // BFPRT method
    int fn3(vector<int>& nums, int start, int end, int rank) {
        while (end - start > 1) {
            if (end - start <= 5) {
                sort(nums.begin() + start, nums.begin() + end);
                return nums[end - rank];
            }
            // grouping sort and find pivot
            int group_id = 0;
            for (int i = start; i < end; i += 5) {
                auto sort_start = nums.begin() + i;
                auto sort_end = nums.begin() + min(i + 5, end);
                sort(sort_start, sort_end);
                // [group_start, group_end)
                auto index_a = start + group_id++;
                auto index_b = i + (min(i + 5, end) - 1 - i) / 2;
                swap(nums[index_a], nums[index_b]);
            }
            int pivot = fn3(nums, start, start + group_id, (group_id + 1) / 2);

            // [start, i) low, [i, k) equal, [k, j) unprocessed, [j, end) large
            int i = start, k = start, j = end;
            for (; k != j;) {
                if (nums[k] < pivot)
                    swap(nums[i++], nums[k++]);
                else if (nums[k] == pivot)
                    ++k;
                else
                    swap(nums[k], nums[--j]);
            }
            auto large_num = end - j, equal_num = k - i;
            if (rank <= large_num)
                start = j;
            else if (rank <= large_num + equal_num)
                return pivot;
            else {
                end = i;
                rank = rank - large_num - equal_num;
            }
        }
        return nums[start];
    }
    // O(nlogn)
    int fn4(const vector<int>& nums, int k) {
        multiset<int> st;
        for (auto elem : nums)
            st.insert(elem);
        auto it = st.begin();
        for (int i = 0; i < nums.size() - k; ++i)
            it++;
        return *it;
    }

  public:
    int findKthLargest(vector<int>& nums, int k) {
        // return fn3(nums, 0, nums.size(), k);
        return fn4(nums, k);
    }
};
// @lc code=end

int main() {
    Solution solution;
    vector<int> vec{3, 2, 3, 1, 2, 4, 5, 5, 6};
    solution.findKthLargest(vec, 4);
    // your test code here
}

/*
// @lcpr case=start
// [3,2,1,5,6,4]\n2\n
// @lcpr case=end

// @lcpr case=start
// [3,2,3,1,2,4,5,5,6]\n4\n
// @lcpr case=end

 */
