class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        //if s1 is longer than s2 return false
        if(s1.length() > s2.length()){
            return false;
        }

        //build frequency arrays for s1 and first window of s2 of size s1
        vector<int> count1(26, 0);
        vector<int> count2(26, 0);
        for(int i=0; i<s1.size(); i++){
            count1[s1[i]-'a']++;
            count2[s2[i]-'a']++;
        }

        //count how many positions match between the 2 arrays
        int matches = 0;
        for(int i=0; i<26; i++){
            if(count1[i] == count2[i]){
                matches++;
            }
        }

        //left pointer of our sliding window
        int l=0;

        //right starts at s1.length() as the first window already contians indices 0 to s1.length()-1
        for(int r=s1.length(); r<s2.length(); r++){

            //before modifying the window check whether all 26 character frequencies match
            if(matches == 26){
                return true;
            }

            //add the incoming character to the current window
            count2[s2[r] - 'a']++;

            //if adding this character makes the frequency equal to the frequency in s1, we have gained one matching character
            if(count1[s2[r] - 'a'] == count2[s2[r] - 'a']){
                matches++;

            //if frequency was previously equal, adding one character makes it unequal, therefore we lose one matching character
            } else if(count1[s2[r] - 'a'] + 1 == count2[s2[r] - 'a']){
                matches--;
            }

            //removing the outgoing character
            count2[s2[l] - 'a']--;
            //if removing this character makes the frequency equal to the frequency in s1, we have gained one matching character
            if(count1[s2[l] - 'a'] == count2[s2[l] - 'a']){
                matches++;

            //if frequency was previously equal, removing one character makes it unequal, therefore we lose one matching character
            } else if(count1[s2[l] - 'a'] - 1 == count2[s2[l] - 'a']){
                matches--;
            }

            //move the left pointer one position forward
            l++;
        }
        
        //check if all 26 frequencies match
        return matches == 26;
    }
};
