/*
 * @lc app=leetcode.cn id=347 lang=cpp
 * @lcpr version=30404
 *
 * [347] 前 K 个高频元素
 */

#include "../common/ListNode.cpp"
#include "../common/TreeNode.cpp"
#include <iostream>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

// @lc code=start
class Solution {
  private:
    vector<int> fn1(const vector<int>& nums, int k) {
        unordered_map<int, int> mp;
        set<pair<int, int>> st;
        vector<int> res;
        for (auto elem : nums)
            if (mp.find(elem) == mp.end()) {
                mp[elem] = 1;
            } else
                ++mp[elem];

        for (const auto& [elem, freq] : mp) {
            st.insert({freq, elem});
        }

        auto it = st.begin();
        int m = st.size();
        for (int i = 0; i < m - k; ++i)
            ++it;

        for (int i = m - k; i < m; ++i) {
            res.push_back(it->second);
            ++it;
        }

        return res;
    }

    vector<int> fn2(vector<int>& nums, int k) {
        unordered_map<int, int> mp;
        set<pair<int, int>> st;
        vector<int> res;

        for (auto elem : nums)
            if (mp.find(elem) == mp.end())
                mp[elem] = 1;
            else
                ++mp[elem];

        for (const auto& [elem, freq] : mp) {
            if (st.size() < k)
                st.insert({freq, elem});
            else if (st.size() == k)
                if (st.begin()->first < freq) {
                    st.erase(st.begin());
                    st.insert({freq, elem});
                }
        }

        for (const auto& [freq, elem] : st)
            res.push_back(elem);

        return res;
    }

    vector<int> fn3(const vector<int>& nums, int k) {
        unordered_map<int, int> mp;
        vector<vector<int>> bucket;
        bucket.resize(nums.size() + 1);
        vector<int> res;

        for (auto elem : nums)
            ++mp[elem];
        for (const auto& [elem, freq] : mp)
            bucket[freq].push_back(elem);
        for (int i = bucket.size() - 1; i >= 0; --i) {
            for (auto elem : bucket[i])
                res.push_back(elem);
            if (res.size() == k)
                return res;
        }
        return res;
    }

  public:
    vector<int> topKFrequent(vector<int>& nums, int k) { return fn3(nums, k); }
};
// @lc code=end

int main() {
    Solution solution;
    vector<int> vec{1, 1, 1, 2, 2, 3};
    solution.topKFrequent(vec, 2);
    // your test code here
}

/*
// @lcpr case=start
// [1,1,1,2,2,3]\n2\n
// @lcpr case=end

// @lcpr case=start
// [1]\n1\n
// @lcpr case=end

// @lcpr case=start
// [1,2,1,2,1,2,3,1,3,2]\n2\n
// @lcpr case=end

 */
