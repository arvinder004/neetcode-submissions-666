class Solution {
public:
    string reorganizeString(string s) {
        //GREEDY METHOD
        
        //step 1: store frequency of characters
        vector<int> freq(26, 0);
        for(char ch: s){
            freq[ch - 'a']++;
        }

        //step 2: find max freq 
        int maxIdx = max_element(freq.begin(), freq.end()) - freq.begin();
        int maxFreq = freq[maxIdx];
        char maxChar = 'a' + maxIdx;

        if(maxFreq > (s.size()+1)/2) return "";

        //step 3: start building res string
        string res (s.size(), ' ');
        int index = 0;
       
        //placing max freq character at even indices
        while(freq[maxIdx] > 0){
            res[index] = maxChar;
            freq[maxIdx]--;
            index += 2;
        }

        //remaining characters
        for(int i=0; i<26; i++){
            while(freq[i] > 0){
                if(index >= s.size()){
                    index = 1;
                }
                res[index] = 'a' + i;
                index += 2;
                freq[i]--;
            }
        }
        return res;
    }
};