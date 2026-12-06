class Solution {
public:
    bool canJump(vector<int>& nums) {
        int n = nums.size();
        vector<bool> dp(n, false);
        dp[0] = true;
        if(dp[n-1])return true;
        for (int i = 0; i < n - 1; i++) {
            if(!dp[i])continue;
            for (int j = 1; j <= min(nums[i],n-i-1); j++) {
                dp[i + j] = true;
                if(dp[n-1])return true;
            }
        }
        return dp[n-1];
    }
};