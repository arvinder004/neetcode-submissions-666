class Solution {
public:

    // My intuition:

    //-----for left and right justified we need to have the length of the line <= maxWidth
    //-----for a line we can use number of words whose combined length with minimum spaces(minimum spaces count will be word.count - 1) is less than the maxWidth.
    //-----for the last line, we will just give single spaces between words and then after the last word will add spaces upto maxWidth


    //ALGORITHM:

    //If we select k words, the minimum length required is: totalWordLength + (k-1) ---- k-1 is the minimum number of spaces
    //we can keep adding words as long as totalWordLength + (k-1) <= maxWidth


    //AFTER IDENTIFYING THE WORDS BELONGING TO A LINE WE HAVE 2 CASES
    //CASE 1:
        //Last line OR only one word
        //left justifying the line
        //put one space between adjacent words
        //add all remaining spaces at the end

    //CASE 2:
        //fully justify the line
        //total spaces = maxWidth - totalWordLength
        //gaps = numberOfWords - 1
        //then -- spacesPerGap = totalSpaces / gaps
        //extraSpaces = totalSpaces % gaps
        //note: if there are any extra spaces then first gap gets it

    vector<string> fullJustify(vector<string>& words, int maxWidth) {
        vector<string> result;
        int n = words.size();
        int i = 0;

        while(i < n){
            //STEP1: Greedily find how many words can fit in this line
            int j = i;
            int totalWordLength = 0;

            while(j < n && totalWordLength + words[j].size() + (j-i) <= maxWidth){
                totalWordLength += words[j].size();
                j++;
            } 

            //NUmber of words in the current line
            int numberOfWords = j - i;

            //Number of spaces needed to make the line exactly maxWidth
            int totalSpaces = maxWidth - totalWordLength;

            string line = "";

            //STEP 2: Last line OR only one word -> left justified
            if(j == n || numberOfWords == 1){
                for(int k=i; k<j; k++){
                    line += words[k];

                    //add one space between adjacent words
                    if(k < j - 1){
                        line += " ";
                    }
                }

                //remaining spaces at the end
                line += string(maxWidth - line.size(), ' ');
            }
            //STEP 3: Normal line -> fully justified
            else {
                //number of gaps between words
                int gaps = numberOfWords - 1;

                //minimum spaces assigned to every gap
                int spacesPerGap = totalSpaces / gaps;

                //extra spaces assigned to leftMost gaps
                int extraSpaces = totalSpaces % gaps;

                for(int k=i; k<j; k++){
                    line += words[k];

                    //no spaces are needed after the last word
                    if(k<j-1){
                        //every gap get SpacesPerGap spaces
                        int spaces = spacesPerGap;

                        //leftmost gaps get one additional space
                        // we give on extraspaces until number of gaps is equal to extra spaces
                        if(k-i < extraSpaces){
                            spaces++;
                        }

                        line += string(spaces, ' ');
                    }
                }
            }
            //store the completed line
            result.push_back(line);

            //move to the first word of the next line
            i = j;
        }
        return result;
    }
};