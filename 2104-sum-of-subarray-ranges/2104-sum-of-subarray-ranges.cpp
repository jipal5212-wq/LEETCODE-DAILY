class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long ans = 0;
        vector<int> left(n), right(n);
        stack<int> st;
        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.top()] <= nums[i])
                st.pop();
            left[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }
        while (!st.empty())
            st.pop();
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.top()] < nums[i])
                st.pop();
            right[i] = st.empty() ? n : st.top();
            st.push(i);
        }
        for (int i = 0; i < n; i++) {
            ans += 1LL * nums[i] * (i - left[i]) * (right[i] - i);
        }
        while (!st.empty())
            st.pop();
        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.top()] >= nums[i])
                st.pop();
            left[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }
        while (!st.empty())
            st.pop();
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.top()] > nums[i])
                st.pop();
            right[i] = st.empty() ? n : st.top();
            st.push(i);
        }
        for (int i = 0; i < n; i++) {
            ans -= 1LL * nums[i] * (i - left[i]) * (right[i] - i);
        }
        return ans;
    }
};