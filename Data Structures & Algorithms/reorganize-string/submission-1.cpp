class Solution {
public:
    string reorganizeString(string s) {
        // STEP 1: COUNT THE FREQUENCY OF EACH CHARACTER
        vector<int> freq(26, 0);
        for(char& c: s){
            freq[c - 'a']++;
        }

        //STEP 2: Create a max heap, each pair contains {frequency, character}
        priority_queue<pair<int, char>> maxHeap;

        //insert all characters with non-zero frequencies into the heap
        for(int i=0; i<26; i++){
            if(freq[i] > 0){
                maxHeap.push({freq[i], 'a' + i});
            }
        }

        string res = "";

        //stores previously used character and its remaining frequency
        //we temporarily hold it outside the heap so we cannot select the same character twice
        pair<int, char> prev = {0, ' '};
        
        //continue while there are characters in the heap or a previously selected character still has occurrences left.
        while(!maxHeap.empty() || prev.first > 0){

            //if the heap is empty but the previous character still has occurences remaining, we cannot place it because it would create adjacent duplicate characters.
            if(prev.first > 0 && maxHeap.empty()){
                return "";
            }

            //get the character with the highest remaining frequency
            auto[count, char_] = maxHeap.top();
            maxHeap.pop();

            //append the selected character to the result
            res += char_;

            //we have used one occurence of this character
            count--;

            //the previous selected character can now be added back because we have placed a different character in between
            if(prev.first > 0){
                maxHeap.push(prev);
            }

            //hold the current character outside the heap, it can be reinserted in the next iteration
            prev = {count, char_};
        }

        return res;
    }
};