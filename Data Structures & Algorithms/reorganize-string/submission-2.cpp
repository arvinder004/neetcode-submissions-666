class Solution {
public:
    //finds index of the character having the highest frequency
    int findMaxIndex(const vector<int>& freq){
        int maxIdx = 0;
        for(int i=1; i<freq.size(); i++){
            if(freq[i] > freq[maxIdx]){
                maxIdx = i;
            }
        }
        return maxIdx;
    }

    string reorganizeString(string s) {
        //STEP 1: Count the frequency of every character
        //We use an array of size 26 because s contains lowercase letters
        vector<int> freq(26, 0);

        for(char ch: s){
            freq[ch-'a']++;
        }

        //STEP 2: Find the maximum frequency of any character
        int maxFreq = *max_element(freq.begin(), freq.end());
        
        //if a character occurs more than ceil(n/2) times, it is impossible to arrange the string without adjacent duplicates
        if(maxFreq > (s.size() + 1)/2){
            return "";
        }

        string res;

        //continue until every character has been placed
        while(res.size() < s.size()){

            // find the character with the highest remaining frequency
            int maxIdx = findMaxIndex(freq);

            char maxChar = 'a' + maxIdx;

            //place the most frequent character in the result
            res += maxChar;

            //decrease its remaining frequency
            freq[maxIdx]--;

            //if its frequency becomes zero, no more occurerences remain
            if(freq[maxIdx] == 0){
                continue;
            }

            //temporarilu store the remaining frequency of the charater we just selected
            int temp = freq[maxIdx];
            
            //temporarily exclude this character from consideration by assigning INT_MIN to its frequency
            //this prevents selecting the same character consecutively
            freq[maxIdx] = INT_MIN;

            //find the next most frequent available character
            int nextMaxIdx = findMaxIndex(freq);
            char nextMaxChar = 'a' + nextMaxIdx;

            //place the second character to seperate consecutive occurences
            res += nextMaxChar;

            //restore the original remaining frequency of the first character
            freq[maxIdx] = temp;

            //decrease the frequency of the second character
            freq[nextMaxIdx]--;
        }
        return res;
    }
};