class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        //hashmap stores the value and the most recent index
        unordered_map<int, int> mp;

        //left and right pointers
        int l = 0, r = 0, res = 0;

        //we expand using r
        for(r=0; r<s.size(); r++){
            //if we have seen this character before
            if(mp.find(s[r]) != mp.end()){
                //if char exists we have found a repeated char
                //to make the window valid again move l to the position immediately after previous occurrence
                //we use max() to ensure that l never moves backwards, the previous occurrence might already be outside our window

                l = max(mp[s[r]] + 1, l);
            }

            //if we have not seen we add/update the index
            mp[s[r]] = r;

            //calculate the length of the current window, it has elements from l to r
            res = max(res, r-l+1);
        }

        //return maxlength
        return res;
    }
};
