#include<iostream>
#include<vector>
using namespace std ;

int solveRec(vector<int> &nums , int x){
    if(x==0){
        return 0 ;
    }

    if(x < 0){
        return INT8_MAX ;
    }

    int mini = INT8_MAX ;
    for(int i = 0 ; i<nums.size() ; i++){
        int ans = solveRec(nums,x-nums[i]) ;
        if(ans != INT8_MAX){
            mini = min(mini , 1+ans) ;
        }
    } 
    return mini ;
}

int solveMem(vector<int> &nums , int x , vector<int>& dp){
    if(x==0){
        return 0 ;
    }

    if(x <0){
        return INT8_MAX ;
    }

    if(dp[x] != -1){
        return dp[x] ;
    }

    int mini = INT8_MAX ;
    for(int i = 0 ; i<nums.size() ; i++){
        int ans = solveRec(nums,x-nums[i]) ;
        if(ans != INT8_MAX){
            mini = min(mini , 1+ans) ;
        }
    } 
    dp[x] = mini ;

    return mini ;
}

int solveTab(vector<int> &nums,int x){

    vector<int> dp(x+1 , INT8_MAX) ;
    dp[0] = 0 ;

    for(int i = 1 ; i<=x ; i++){
        for(int j = 0 ; j<nums.size() ; j++){
            if(i - nums[j] >= 0 && dp[i-nums[j]] != INT8_MAX){
                dp[i] = min(dp[i] , 1 + dp[i-nums[j]]) ;
            }
        }
    }

    if(dp[x] != INT8_MAX){
        return -1 ;
    }

    return dp[x] ;
}
// int minElement(vector<int>& nums,int x){
//     int ans = solveRec(nums,x) ;

//     if(ans == INT8_MAX){
//         return -1 ;
//     }
//     return ans ;
// }

int minElement(vector<int>& nums,int x){
    vector<int> dp(x+1 ,-1) ;
    int ans = solveMem(nums ,x , dp) ;

    if(ans == INT8_MAX){
        return -1 ;
    }
    else{
        return ans ;
    }
}

int main(){
    int n ;
    cin >> n ;
    vector<int> nums(n) ;

    for(int i = 0 ; i<n ; i++){
        cin >> nums[i] ;
    }

    int required ;
    cin >> required ;

    int ans = minElement(nums,required) ;
    cout << ans ;

    return  0 ;
}