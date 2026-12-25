#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int numberOfPermutations(int n, vector<vector<int>>& requirements) {
        const int MOD = 1e9 + 7;
        vector<int> req(n, -1);
        int maxInv = 0;

        for (const auto& r : requirements) {
            req[r[0]] = r[1];
            maxInv = max(maxInv, r[1]);
        }

        
        if (req[0] > 0) return 0;
        req[0] = 0;

        
        vector<vector<int>> dp(n, vector<int>(maxInv + 1, 0));
        dp[0][0] = 1;

        for (int i = 1; i < n; ++i) {
            int low = (req[i] != -1) ? req[i] : 0;
            int high = (req[i] != -1) ? req[i] : maxInv;

            for (int j = low; j <= high; ++j) {
                
                for (int k = 0; k <= min(i, j); ++k) {
                    dp[i][j] = (dp[i][j] + dp[i - 1][j - k]) % MOD;
                }
            }
        }

        return dp[n - 1][req[n - 1]];
    }
};
