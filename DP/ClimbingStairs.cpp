#include<vector>
using namespace std;

/**
 * @brief Recursive approach (Brute Force).
 *
 * Calculates the number of ways to reach stair i
 * by taking either 1 or 2 steps.
 *
 * @param i Current stair.
 * @return Number of distinct ways.
 *
 * @complexity
 * Time: O(2^n)
 * Space: O(n) recursion stack.
 */
int recursive(int i){

    // Base cases
    if (i == 0 || i == 1)
        return 1;

    return recursive(i - 1) + recursive(i - 2);
}

/**
 * @brief Memoization approach (Top-Down DP).
 *
 * Stores previously calculated results
 * to avoid repeated recursive calculations.
 *
 * @param i Current stair.
 * @param dp Memoization array.
 * @return Number of distinct ways.
 *
 * @complexity
 * Time: O(n)
 * Space: O(n) DP array + O(n) recursion stack.
 */
int memoized(int i, vector<int> &dp){

    // Base cases
    if (i == 0 || i == 1)
        return 1;

    // Return previously calculated result
    if (dp[i] != -1)
        return dp[i];

    // Calculate and store the result
    return dp[i] = memoized(i - 1, dp) + memoized(i - 2, dp);
}

/**
 * @brief Tabulation approach (Bottom-Up DP).
 *
 * Builds the DP array iteratively using
 * previously calculated subproblem results.
 *
 * @param n Total number of stairs.
 * @return Number of distinct ways.
 *
 * @complexity
 * Time: O(n)
 * Space: O(n) DP array.
 */
int tabulated(int n){

    // Initialize DP array
    vector<int> dp(n + 1, 0);

    // Base cases
    dp[0] = 1;
    dp[1] = 1;

    // Build DP table
    for (int i = 2; i <= n; i++)
    {
        dp[i] = dp[i - 1] + dp[i - 2];
    }

    return dp[n];
}

/**
 * @brief Main function.
 *
 * Select the desired approach here.
 *
 * @param n Total number of stairs.
 * @return Number of distinct ways to climb n stairs.
 */
int climbStairs(int n){

    // Approach 1: Recursion
    // return recursive(n);

    // Approach 2: Memoization
    // vector<int> dp(n + 1, -1);
    // return memoized(n, dp);

    // Approach 3: Tabulation
    return tabulated(n);
}