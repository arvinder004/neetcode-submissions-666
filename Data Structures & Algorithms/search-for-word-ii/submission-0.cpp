class TrieNode {
public:
    // Each node can have up to 26 children (a-z).
    // children[i] represents the next character in the Trie.
    TrieNode* children[26];

    // Stores the index of the word in the original words array.
    // -1 means no complete word ends at this Trie node.
    int idx;

    // Number of words that are still present in the Trie
    // and pass through this node.
    // Used to identify and prune unnecessary Trie branches.
    int refs;

    TrieNode() {

        // Initially, no children exist.
        for (int i = 0; i < 26; ++i) {
            children[i] = nullptr;
        }

        // No word ends at this node initially.
        idx = -1;

        // Initially, no words pass through this node.
        refs = 0;
    }

    void addWord(const string& word, int i) {

        // Start inserting the word from the root.
        TrieNode* cur = this;

        // This word passes through the root.
        cur->refs++;

        // Insert each character of the word into the Trie.
        for (char c : word) {

            // Convert character into an index from 0 to 25.
            int index = c - 'a';

            // If the required child does not exist,
            // create a new Trie node.
            if (!cur->children[index]) {
                cur->children[index] = new TrieNode();
            }

            // Move to the child representing the current character.
            cur = cur->children[index];

            // This word also passes through the current node.
            cur->refs++;
        }

        // We have reached the end of the word.
        // Store its index so we can retrieve it from words later.
        cur->idx = i;
    }
};


class Solution {
public:
    //stores all words found on the board.
    vector<string> res;

    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        //STEP 1: BUILD THE TRIE

        //create the root node of the trie
        TrieNode* root = new TrieNode();

        //insert every word into the trie
        for(int i=0; i<words.size(); i++){
            root->addWord(words[i], i);
        }

        //STEP 2: Start dfs from every board cell
        for(int row = 0; row<board.size(); row++){
            for(int col=0; col<board[0].size(); col++){
                //start searching from the current cell
                //dfs returns the number of newly discovered words
                //subtract that number from root->refs becuase those words have already been found
                root->refs -= dfs(board, root, row, col, words);
            }
        }
        return res;
    }

    int dfs(auto& board, TrieNode* node, int r, int c,
            auto& words) {

        // STEP 3: BASE CASES / INVALID MOVES

        // Stop if:
        // 1. We go outside the board boundaries.
        // 2. The current cell is already visited.
        // 3. The current board character does not exist
        //    as a child of the current Trie node.
        if (r < 0 || c < 0 ||
            r >= board.size() ||
            c >= board[0].size() ||
            board[r][c] == '*' ||
            !node->children[board[r][c] - 'a']) {

            return 0;
        }

        // STEP 4: MARK THE CURRENT BOARD CELL AS VISITED

        // Save the original character before modifying the board.
        char temp = board[r][c];

        // Mark this cell as visited so we cannot reuse it
        // during the current DFS path.
        board[r][c] = '*';

        // Store the current Trie node as prev.
        // We need it later if we remove the child node
        // after discovering all words in that Trie branch.
        TrieNode* prev = node;

        // Move to the Trie child corresponding to the
        // character present in the current board cell.
        node = node->children[temp - 'a'];

        // Counts how many new words are discovered
        // during this DFS call and its recursive calls.
        int found = 0;

        // STEP 5: CHECK WHETHER A COMPLETE WORD IS FOUND

        // If idx is not -1, a complete word ends at this Trie node.
        if (node->idx != -1) {

            // Retrieve the original word using its stored index.
            res.push_back(words[node->idx]);

            // Mark this word as already found.
            // This prevents adding the same word again.
            node->idx = -1;

            // One new word has been discovered.
            found++;
        }

        // STEP 6: EXPLORE ALL FOUR DIRECTIONS

        // Move DOWN.
        found += dfs(board, node, r + 1, c, words);

        // Move UP.
        found += dfs(board, node, r - 1, c, words);

        // Move RIGHT.
        found += dfs(board, node, r, c + 1, words);

        // Move LEFT.
        found += dfs(board, node, r, c - 1, words);

        // STEP 7: BACKTRACK

        // Restore the original character.
        // This allows other DFS paths to use this cell.
        board[r][c] = temp;

        // STEP 8: UPDATE TRIE REFERENCES / PRUNING

        // Decrease the number of remaining words passing
        // through this Trie node by the number we just found.
        node->refs -= found;

        // If refs becomes zero, no undiscovered words
        // remain in this Trie branch.
        if (!node->refs) {

            // Remove this branch from its parent.
            // Future DFS calls will skip this branch entirely.
            prev->children[temp - 'a'] = nullptr;
        }

        // Return the number of newly discovered words
        // from this DFS call.
        return found;
    }
};
