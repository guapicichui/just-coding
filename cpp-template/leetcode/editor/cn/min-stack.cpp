/*
 * @lc app=leetcode.cn id=155 lang=cpp
 * @lcpr version=30404
 *
 * [155] 最小栈
 */

#include "../common/ListNode.cpp"
#include "../common/TreeNode.cpp"
#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

// @lc code=start
class MinStack {
    //   private:
    //     vector<int> arr;
    //     set<pair<int, int>> index_heap;

    //   public:
    //     MinStack() {}

    //     void push(int value) {
    //         auto index = arr.size();
    //         arr.push_back(value);
    //         index_heap.insert({value, index});
    //     }

    //     void pop() {
    //         auto val = arr.back();
    //         arr.pop_back();
    //         auto index = arr.size();
    //         index_heap.erase({val, index});
    //     }

    //     int top() { return arr.back(); }

    //     int getMin() { return index_heap.begin()->first; }
  private:
    vector<pair<int, int>> min_stack; // <val, global_min>

  public:
    MinStack() {}

    void push(int value) {
        if (min_stack.empty())
            min_stack.push_back({value, value});
        else {
            auto [val, global_min] = min_stack.back();
            min_stack.push_back({value, min(global_min, value)});
        }
    }

    void pop() { min_stack.pop_back(); }

    int top() { return min_stack.back().first; }

    int getMin() { return min_stack.back().second; }
};

/**
 * Your MinStack object will be instantiated and called as such:
 * MinStack* obj = new MinStack();
 * obj->push(value);
 * obj->pop();
 * int param_3 = obj->top();
 * int param_4 = obj->getMin();
 */
// @lc code=end

int main() {
    Solution solution;
    // your test code here
}

/*
// @lcpr case=start
//
["MinStack","push","push","push","getMin","pop","top","getMin"]\n[[],[-2],[0],[-3],[],[],[],[]]\n
// @lcpr case=end

 */
