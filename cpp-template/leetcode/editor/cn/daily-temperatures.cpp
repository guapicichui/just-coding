/*
 * @lc app=leetcode.cn id=739 lang=cpp
 * @lcpr version=30404
 *
 * [739] 每日温度
 */

#include "../common/ListNode.cpp"
#include "../common/TreeNode.cpp"
#include <iostream>
#include <set>
#include <stack>
#include <string>
#include <vector>

using namespace std;

// @lc code=start
class Solution {
  public:
    vector<int> fn1(vector<int>& temperatures) {
        set<pair<int, int>> st;
        for (int i = 0; i < temperatures.size(); ++i) {
            int temp = temperatures[i];

            while (!st.empty() && st.begin()->first < temp) {
                int index = st.begin()->second;
                temperatures[index] = i - index;
                st.erase(st.begin());
            }
            st.emplace(temp, i);
            temperatures[i] = 0;
        }

        return temperatures;
    }

    vector<int> fn2(vector<int>& temperatures) {
        stack<pair<int, int>> st;
        for (int i = 0; i < temperatures.size(); ++i) {
            while (!st.empty() && st.top().first < temperatures[i]) {
                temperatures[st.top().second] = i - st.top().second;
                st.pop();
            }
            st.push({temperatures[i], i});
            temperatures[i] = 0;
        }

        return temperatures;
    }

    vector<int> dailyTemperatures(vector<int>& temperatures) {
        return fn2(temperatures);
    }
};
// @lc code=end

int main() {
    Solution solution;
    vector<int> vec{73, 74, 75, 71, 69, 72, 76, 73};
    solution.dailyTemperatures(vec);
    // your test code here
}

/*
// @lcpr case=start
// [73,74,75,71,69,72,76,73]\n
// @lcpr case=end

// @lcpr case=start
// [30,40,50,60]\n
// @lcpr case=end

// @lcpr case=start
// [30,60,90]\n
// @lcpr case=end

 */
