class Solution {
public:
    vector<int> dp;

    bool solve(int index, string& s, vector<string>& wordDict){
        //base case
        if(index == s.size()){
            return true;
        }

        //if dp[index] is already calculated then return it
        if(dp[index] != -1){
            return dp[index];
        }

        //iterate through every word in wordDict
        for(const auto &word: wordDict){
            //check if a word matches s starting at i
            if(s.substr(index, word.size()) == word){
                int nextIndex = index + word.size();
                if (solve(nextIndex, s, wordDict)){
                    dp[index] = true;
                    return true;
                }
            }
        }
        dp[index] = false;
        return false;
    }

    bool wordBreak(string s, vector<string>& wordDict) {
        dp.resize(s.size(), -1);
        return solve(0, s, wordDict);
    }
};
