class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        if(s1.length() > s2.length()){
            return false;
        }

        unordered_map<char, int> count1;
        for(char c: s1){
            count1[c]++;
        }

        int need = count1.size();

        for(int i=0; i<s2.length(); i++){
            unordered_map<char, int> count2;
            int curr = 0;
            for(int j=i; j<s2.length(); j++){
                char c = s2[j];
                count2[c]++;

                if(count1[c] < count2[c]){
                    break;
                }

                if(count1[c] == count2[c]){
                    curr++;
                }

                if(curr == need){
                    return true;
                }
            }
        }
        return false;
    }
};
