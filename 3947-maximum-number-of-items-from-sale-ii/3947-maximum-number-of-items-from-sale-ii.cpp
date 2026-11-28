class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int mx = 0, minP = INT_MAX;
        vector<int> freq(n + 1, 0);
        for (auto& x : items) {
            freq[x[0]]++;
            mx = max(mx, x[0]);
            minP = min(minP, x[1]);
        }
        for (int i = 1; i <= mx; i++) {
            for (int j = 2 * i; j <= mx; j += i) {
                freq[i] += freq[j];
            }
        }
        vector<pair<int, int>> v;
        for (auto& x : items) {
            int factor = x[0], price = x[1];
            int gain = freq[factor] - 1;
            if (gain > 0 && price < 2LL * minP) {
                v.push_back({price, gain});
            }
        }
        sort(v.begin(), v.end());
        long long ans = 0, rem = budget;
        for (auto& [price, gain] : v) {
            long long take = min((long long)gain, rem / price);
            ans += 2 * take;
            rem -= take * price;
        }
        ans += rem / minP;
        return ans;
    }
};