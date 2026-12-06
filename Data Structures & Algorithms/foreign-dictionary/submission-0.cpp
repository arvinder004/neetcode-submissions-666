class Solution {
   public:
    // we can use topological sort to sort the elements in the order they appear and then we will
    // return the order as the word

    // we will create directed graph from the given words
    // we compare adjacent words and not every possible pair

    // build the directed graph
    // every character is a node and ordering is a directed edge

    // appply topological sorting
    //  ----calculate the indegree of every character
    //  ----add all characters with indegree 0 to a queue
    //  ----pop a character and append it to the answer
    //  ----reduce indegree of the neighbors
    //  ----if a neighbors indegree becomes 0, add it to the queue
    //  ----continue until the queue is empty

    // edge cases
    //----prefix case: ["abc", "ab"] is invalid because a longer word appears before its own prefix
    //----unique characters: we must include every character appearing in the input
    string foreignDictionary(vector<string>& words) {
        // STEP 1: INITIALIZE THE GRAPH AND COLLECT UNIQUE CHARACTERS
        unordered_map<char, vector<char>> adj;
        unordered_map<char, int> indegree;
        unordered_set<char> chars;

        // collect all unique characters
        for (string word : words) {
            for (char c : word) {
                chars.insert(c);

                // every character starts with zero incoming edges, as we discover ordering
                // relationships, we will increase the indegree of the destination character
                indegree[c] = 0;
            }
        }

        // STEP 2: COMPARE ADJACENT WORDS AND CONSTRUCT EDGES
        for (int i = 0; i < words.size() - 1; i++) {
            string word1 = words[i];
            string word2 = words[i + 1];

            int minLen = min(word1.size(), word2.size());

            for (int j = 0; j < minLen; j++) {
                // find first differing character
                if (word1[j] != word2[j]) {
                    // create a directed edge
                    adj[word1[j]].push_back(word2[j]);

                    // increase indegree of destination character
                    indegree[word2[j]]++;

                    // stop after finding the first difference
                    break;
                }
            }

            // invalid prefix condition
            if (word1.size() > word2.size() && word1.substr(0, minLen) == word2) {
                return "";
            }
        }
        // STEP 3: INITIALIZE QUEUE FOR KAHN'S ALGORITHM
        queue<char> q;

        // add all characters with indegree 0
        for (char c : chars) {
            if (indegree[c] == 0) {
                q.push(c);
            }
        }

        // STEP 4: Perform BFS-based topological sort
        string ans = "";

        while (!q.empty()) {
            char node = q.front();
            q.pop();

            // add the character to the answer
            ans += node;

            for (char neighbor : adj[node]) {
                // reduce the indegree of every neighbor
                indegree[neighbor]--;

                // if any neighbors indegree is zero then push it to the queue
                if (indegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }

        // STEP 5: Detect cycles and return the answer
        // we need to check whether every unique character was processed
        // is sizes differ then a cycle exists and we cannot produce a valid ordering
        if (ans.size() != chars.size()) {
            return "";
        }

        return ans;
    }
};
