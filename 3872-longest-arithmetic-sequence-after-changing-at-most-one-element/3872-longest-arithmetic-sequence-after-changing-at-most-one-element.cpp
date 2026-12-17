class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2)
            return n;
        vector<long long> d(n - 1);
        for (int i = 0; i < n - 1; i++)
            d[i] = (long long)nums[i + 1] - nums[i];
        vector<int> L(n - 1, 1), R(n - 1, 1);
        for (int i = 1; i < n - 1; i++) {
            if (d[i] == d[i - 1])
                L[i] = L[i - 1] + 1;
        }
        for (int i = n - 3; i >= 0; i--) {
            if (d[i] == d[i + 1])
                R[i] = R[i + 1] + 1;
        }
        int ans = 1;
        for (int i = 0; i < n - 1; i++)
            ans = max(ans, L[i] + 1);
        ans = min(n, ans + 1);
        for (int i = 1; i < n - 1; i++) {
            long long x = (long long)nums[i + 1] - nums[i - 1];
            if (x % 2 != 0)
                continue;
            long long diff = x / 2;
            int left = 0, right = 0;
            if (i - 2 >= 0 && d[i - 2] == diff)
                left = L[i - 2];
            if (i + 1 < n - 1 && d[i + 1] == diff)
                right = R[i + 1];
            ans = max(ans, left + right + 3);
        }
        return min(n, ans);
    }
};