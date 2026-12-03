class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        int n = s.size();

        vector<int> dp(n+1);

        dp[n] = true;

        for(int i=n-1; i>=0; i--){
            for(auto& word: wordDict){
                int len = word.size();

                if(i + len <= n && s.substr(i, len) == word){
                    if(dp[i + len]){
                        dp[i] = true;
                        break;
                    }
                }
            }
        }
        return dp[0];
    }
};
