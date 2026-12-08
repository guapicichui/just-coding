/*
 * @lc app=leetcode.cn id=394 lang=cpp
 * @lcpr version=30404
 *
 * [394] 字符串解码
 */

#include "../common/ListNode.cpp"
#include "../common/TreeNode.cpp"
#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

// @lc code=start
class Solution {
  public:
    string fn1(const string& s) {
        stack<pair<int, string>> st;
        string cur;
        int num = 0;

        for (char c : s) {
            if (c >= '0' && c <= '9') {
                num = num * 10 + (c - '0');
            } else if (c == '[') {
                st.emplace(num, cur);
                num = 0;
                cur.clear();
            } else if (c == ']') {
                auto [last_num, last_sub] = st.top();
                st.pop();

                while (last_num--)
                    last_sub += cur;

                cur = std::move(last_sub);
            } else {
                cur += c;
            }
        }

        return cur;
    }

    pair<string, int> fn2(const string& s, int start) {
        string cur;
        int num = 0;
        int i = start;
        for (; i < s.size(); ++i) {
            if (s[i] >= '0' && s[i] <= '9')
                num = num * 10 + s[i] - '0';
            else if (s[i] == '[') {
                string sub_str;
                auto [str, end] = fn2(s, i + 1);
                while (num--)
                    sub_str += str;
                cur += sub_str;
                i = end;
                num = 0;
            } else if (s[i] == ']') {
                break;
            } else {
                cur += s[i];
            }
        }
        return {std::move(cur), i};
    }

    string decodeString(string s) { return fn2(s, 0).first; }
};
// @lc code=end

int main() {
    Solution solution;
    solution.decodeString("3[a]2[bc]");
    // your test code here
}

/*
// @lcpr case=start
// "3[a]2[bc]"\n
// @lcpr case=end

// @lcpr case=start
// "3[a2[c]]"\n
// @lcpr case=end

// @lcpr case=start
// "2[abc]3[cd]ef"\n
// @lcpr case=end

 */
