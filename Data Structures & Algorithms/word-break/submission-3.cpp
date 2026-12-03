class Solution {
public:
    unordered_set<string> st;
    vector<int> dp;
    int maxLen = 0;

    bool solve(int index, string& s){
        //base case
        if(index == s.size()){
            return true;
        }

        if(dp[index] != -1){
            return dp[index];
        }

        for(int len=1; len <= maxLen && index + len <= s.size(); len++){
            string word = s.substr(index, len);
            if(st.find(word) != st.end()){
                if(solve(index+len, s)){
                    return dp[index] = true;
                }
            }
        }
        return dp[index] = false;
    }

    bool wordBreak(string s, vector<string>& wordDict) {
       for(auto &word: wordDict){
        st.insert(word);
        maxLen = max(maxLen, (int)word.size());
       }

       dp.resize(s.size(), -1);

       return solve(0, s);
    }
};
