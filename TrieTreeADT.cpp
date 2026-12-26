#include <iostream>
using namespace std;

class Trie
{
public:
    Trie();//
    ~Trie();//
    Trie(const Trie&) = delete;
    Trie &operator=(const Trie&) = delete;
    bool insertWord(const std::string& word); 
    bool searchForWord(const std::string& word, bool fullWordSearch = false) const;
    bool deleteWord(const std::string& word);          
    void printWords() const;
    int countTrieNodes() const;
private:
    static const int NUM_LETTERS = 27;                 
    static const int END_MARK  = NUM_LETTERS- 1;
    struct TrieNode
    {
        TrieNode* child[NUM_LETTERS];
    };
    typedef TrieNode* TrieNodePTR;
    static bool indexOf(char c, int& index);           
    static bool isStorable(const std::string& word);   // all a-z, and not empty
    TrieNodePTR createNode();//
    int countNodes(TrieNodePTR node) const;
    int countChildren(TrieNodePTR node) const;
    void printAllWords(TrieNodePTR node, const std::string& prefix) const;
    void destroySubtree(TrieNodePTR &node);//
    bool deleteHelper(TrieNodePTR node, const std::string& word, size_t depth, bool& found);
    TrieNodePTR m_Root;
};

