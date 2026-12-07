class Solution {
public:
    // every palindrom has a center and we expand outwards from that center to find the longest palindrome.
    //there are 2 possibilities
    //odd length palindrome. has one character in the middle (l = i, r = i)
    //even length palindrom has 2 characters in the middle (l = i, r = i+1)

    //for every index, we try both possibilities and expand outwards as long as:
    //-----the left pointer stays within the string
    //-----the right pointer stays within the string
    //-----both characters are equal

    //whenever we find a valid palindrome longer than our current best, we updare its starting index and length
    string longestPalindrome(string s) {
        //resIndex stores starting index, resLen stores the length of the longest palindrome found
        int resIndex = 0, resLen = 0;

        //consider every character as a potential center of a palindrom
        for(int i=0; i<s.size(); i++){
            //ODD LENGTH PALINDROME
            int l = i, r = i;
            //expand outwards as long as left and right stay within the string and characters at both pointers are equal.
            while(l >= 0 && r<s.size() && s[l] == s[r]){
                //calculate current palindromes length, if it is longer than previous length then update the starting index and max length
                if(r-l+1>resLen){
                    resIndex = l;
                    resLen = r-l+1;
                }

                //expand outwards
                l--; r++;
            }

            //EVEN LENGTH PALINDROME
            //center lies between 2 adjacent centers
            l = i, r = i+1;
            while(l>=0 && r<s.size() && s[l] == s[r]){
                if(r-l+1 > resLen){
                    resIndex = l;
                    resLen = r-l+1;
                }
                l--; r++;
            }
        }

        //extract and return the longest palindrome
        return s.substr(resIndex, resLen);
    }
};
