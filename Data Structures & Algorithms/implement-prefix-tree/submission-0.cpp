class PrefixTree {
public:
    struct trieNode{
        bool isEndOfWord;
        trieNode *children[26];
    };

    trieNode* getNode(){
        trieNode* newNode = new trieNode();
        newNode -> isEndOfWord = false;

        for(int i=0; i<26; i++){
            newNode->children[i] = NULL;
        }

        return newNode;
    }

    trieNode* root;

    // Trie(){
    // }

    PrefixTree() {
        root = getNode();
    }
    
    void insert(string word) {
        trieNode* crawler = root;

        for(int i=0; i<word.length(); i++){
            int index = word[i] - 'a';

            if(crawler->children[index] == NULL){
                crawler->children[index] = getNode();
            }

            crawler = crawler->children[index];
        }
        crawler->isEndOfWord = true;
    }
    
    bool search(string word) {
        trieNode* crawler = root;

        for(int i=0; i<word.length(); i++){
            int index = word[i] - 'a';

            if(crawler->children[index] == NULL){
                return false;
            }

            crawler = crawler->children[index];
        }
        if(crawler != NULL && crawler->isEndOfWord == true){
            return true;
        }
        return false;
    }
    
    bool startsWith(string prefix) {
        trieNode* crawler = root;

        int i = 0;
        for(; i<prefix.length(); i++){
            int index = prefix[i] - 'a';

            if(crawler->children[index] == NULL){
                return false;
            }

            crawler = crawler->children[index];
        }
        if(i == prefix.length()){
            return true;
        }
        return false;
    }
};
