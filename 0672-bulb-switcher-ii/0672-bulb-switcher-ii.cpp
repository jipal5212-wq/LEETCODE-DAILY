class Solution {
public:
    int flipLights(int n, int presses) {
        set<vector<int>> s;
        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);
            if (cnt > presses || (presses - cnt) % 2)
                continue;
            vector<int> a(n, 1);
            for (int i = 0; i < 4; i++) {
                if (!(mask & (1 << i)))
                    continue;
                for (int j = 0; j < n; j++) {
                    if (i == 0)
                        a[j] ^= 1;
                    else if (i == 1 && (j + 1) % 2 == 0)
                        a[j] ^= 1;
                    else if (i == 2 && (j + 1) % 2 == 1)
                        a[j] ^= 1;
                    else if (i == 3 && j % 3 == 0)
                        a[j] ^= 1;
                }
            }
            s.insert(a);
        }
        return s.size();
    }
};
