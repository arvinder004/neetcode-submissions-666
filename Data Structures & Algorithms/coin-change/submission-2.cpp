class Solution {
public:
    // Memoization map:
    // memo[amount] stores the minimum number of coins required to construct the given amount.
    unordered_map<int, int> memo;

    // Recursive DFS function to find the minimum coins required to construct the given amount.
    int dfs(int amount, vector<int>& coins) {

        // BASE CASE:
        // If the remaining amount is 0, we don't need any more coins.
        if (amount == 0) return 0;

        // MEMOIZATION CHECK:
        // If we have already calculated the minimum coins for this amount, return the stored result instead of exploring it again.
        if (memo.find(amount) != memo.end())
            return memo[amount];

        // Initially assume that the current amount cannot be constructed.
        int res = INT_MAX;

        // EXPLORE ALL POSSIBLE CHOICES:
        // Try using every available coin denomination.
        for (int coin : coins) {

            // We can only use this coin if its value does not exceed the remaining amount.
            if (amount - coin >= 0) {

                // RECURSIVE CALL:
                // After choosing this coin, the remaining amount becomes (amount - coin).
                // Recursively calculate the minimum coins needed to construct that remaining amount.
                int result = dfs(amount - coin, coins);

                // If the remaining amount can be constructed, consider using the current coin.
                if (result != INT_MAX) {

                    // Total coins = 1 (current coin) + minimum coins for remaining amount.
                    // Update res if this choice gives us a smaller answer.
                    res = min(res, 1 + result);
                }
            }
        }

        // STORE THE RESULT:
        // We have explored all possible coin choices for this amount.
        // Store the minimum number of coins in the memoization map so that future calls can reuse this result.
        memo[amount] = res;

        // Return the minimum coins required for this amount.
        return res;
    }

    int coinChange(vector<int>& coins, int amount) {

        // Start DFS with the complete target amount.
        // The recursion will break the problem into smaller amounts.
        int minCoins = dfs(amount, coins);

        // If the target amount cannot be constructed,
        // return -1 as required by the problem.
        if (minCoins == INT_MAX) return -1;

        // Otherwise, return the minimum number of coins required.
        return minCoins;
    }
};