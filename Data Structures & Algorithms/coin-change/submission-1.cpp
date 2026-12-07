class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {

        // If the target amount is 0 or negative, no coins are needed.
        // We can form amount = 0 using exactly 0 coins.
        if(amount < 1) return 0;

        // dp[i] represents the minimum number of coins required to make the amount 'i' using the given denominations.
        // We create a DP array of size amount + 1 because we need to calculate answers for amounts from 0 to amount.
        vector<int> dp(amount+1);

        // Base case:
        // dp[0] = 0 because we need 0 coins to make amount 0.
        // Since the vector is initialized with 0, this is already handled.

        // Calculate the minimum coins required for every amount
        // starting from 1 up to the target amount.
        for(int i=1; i<amount+1; i++){

            // Initially assume that amount 'i' cannot be formed.
            // INT_MAX represents an impossible/unreachable state.
            dp[i] = INT_MAX;

            // Try using every available coin denomination
            // to construct the current amount 'i'.
            for(int coin: coins){

                // We can use this coin only if:
                // 1. Its value is less than or equal to the current amount.
                // 2. The remaining amount (i - coin) is achievable.
                //
                // The second condition prevents adding 1 to INT_MAX,
                // which could cause integer overflow.
                if(coin <= i && dp[i-coin] != INT_MAX){

                    // If we use the current coin:
                    // - We need 1 coin for the current denomination.
                    // - We need dp[i-coin] coins to make the remaining amount.
                    //
                    // Therefore, total coins = 1 + dp[i-coin].
                    //
                    // Take the minimum between the previously calculated
                    // answer and the answer obtained using this coin.
                    dp[i] = min(dp[i], 1+dp[i-coin]);
                }
            }
        }

        // If dp[amount] is still INT_MAX, it means no combination
        // of the given denominations can form the target amount.
        if(dp[amount] == INT_MAX) return -1;

        // Otherwise, return the minimum number of coins required
        // to make the target amount.
        return dp[amount];
    }
};