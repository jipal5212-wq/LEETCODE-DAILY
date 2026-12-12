class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        const long long M = 1e5;
        vector<long long> a;
        for (int x : nums) {
            a.push_back(abs((long long)x));
        }
        sort(a.rbegin(), a.rend());
        long long ans = M * a[0] * a[1];
        if (n >= 4) {
            sort(nums.begin(), nums.end());

            long long x = 1LL * nums[n - 1] * nums[n - 2] * nums[n - 3];
            long long y = 1LL * nums[0] * nums[1] * nums[n - 1];

            ans = max(ans, max(x, y));
        }
        return ans;
    }
};
