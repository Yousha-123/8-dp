#include <iostream>
#include <vector>
#include <algorithm> // For std::max

using namespace std;

// Recursive function with memoization
int solveMem(vector<int> &nums, int n, vector<int> &dp) {
    // Base case
    if (n < 0) {
        return 0;
    }

    if (n == 0) {
        return nums[0];
    }

    if (dp[n] != -1) {
        return dp[n];
    }

    int include = solveMem(nums, n-2, dp) + nums[n];
    int exclude = solveMem(nums, n-1, dp);

    dp[n] = max(include, exclude);

    return dp[n];
}

// Tabulation approach
int solveTab(vector<int> &nums) {
    int n = nums.size();
    if (n == 0) return 0;
    if (n == 1) return nums[0];

    vector<int> dp(n, 0);
    dp[0] = nums[0];
    dp[1] = max(nums[0], nums[1]);

    for (int i = 2; i < n; ++i) {
        dp[i] = max(dp[i-1], dp[i-2] + nums[i]);
    }

    return dp[n-1];
}

int main() {
    int n;
    cin >> n;

    vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        cin >> nums[i];
    }

    // Initialize dp vector with -1 for memoization
    vector<int> dp(n, -1);
    
    // Use the memoized solution
    cout << solveMem(nums, n-1, dp) << endl;

    // Alternatively, use the tabulated solution
    // cout << solveTab(nums) << endl;

    return 0;
}
