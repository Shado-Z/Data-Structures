#include <iostream>
#include "TrieTreeADT.cpp"
using namespace std;

Trie::Trie(){
    m_Root = createNode();
}

void Trie::destroySubtree(TrieNodePTR &node){
    if(node){
        for(int i = 0; i < NUM_LETTERS; i++){
            destroySubtree(node->child[i]);
        }
        delete node;
        node = nullptr;
    }
}

Trie::~Trie(){
    destroySubtree(m_Root);
}

Trie::TrieNodePTR Trie::createNode(){
    TrieNodePTR node = new TrieNode;
    for(int i = 0; i < NUM_LETTERS; i++){
        node->child[i] = nullptr;
    }
    return node;
}

int Trie::countNodes(TrieNodePTR node) const{
    if(!node) return 0;
    int count = 1;
    for(int i = 0; i < NUM_LETTERS; i++){
        count += countNodes(node->child[i]);
    }
    return count;
}

int Trie::countTrieNodes() const{
    return countNodes(m_Root);
}

int Trie::countChildren(TrieNodePTR node) const{
    if(!node) return 0;

    int count = 0;
    for(int i = 0; i < NUM_LETTERS; i++){
        if(node->child[i]) count++;
    }
    return count;
}

bool Trie::isStorable(const string& word){
    if(word.empty()) return 0;
    for(char c : word){
        if(c > 'z' || c < 'a') return 0;
    }
    return 1;
}

bool Trie::indexOf(char c, int& index){
    if(c == '.') {
        index = NUM_LETTERS- 1;
        return 1;
    }
    if(c > 'z' || c < 'a') return 0;
    index = c - 'a';
    return 1;
}

bool Trie::insertWord(const string& word){
    if(!isStorable(word)) return 0;
    string add = word + '.';
    TrieNodePTR cur = m_Root;
    for(char c : add){
        int index;
        if(!indexOf(c, index)) return 0;
        if(!(cur->child[index])) cur->child[index] = createNode();
        cur = cur->child[index];
    }
    return 1;
}

bool Trie::searchForWord(const string& word, bool fullWordSearch) const{
    if(!isStorable(word)) return 0;
    string searching = fullWordSearch ? word + '.' : word;
    TrieNodePTR  cur = m_Root;
    for(char c : searching){
        int index;
        if(!indexOf(c, index)) return 0;
        if(!(cur->child[index])) return 0;
        cur = cur->child[index];
    }
    return 1;
}

bool Trie::deleteHelper(TrieNodePTR node, const string& word, size_t depth, bool& found){
    if (depth == word.size()){
        found = true;
        return true;
    }
    int index = 0;
    if (!indexOf(word[depth], index))
        return false;
    if (node->child[index] == NULL)
        return false;
    bool childNowEmpty = deleteHelper(node->child[index], word, depth + 1, found);
    if (found && childNowEmpty){
        delete node->child[index];
        node->child[index] = NULL;
        return countChildren(node) == 0;
    }
    return false;
}

bool Trie::deleteWord(const std::string& word){
    if (!isStorable(word))
        return false;
    bool found = false;
    deleteHelper(m_Root, word + ".", 0, found);
    return found;
}

void Trie::printAllWords(TrieNodePTR node, const string& prefix) const{
    if (node->child[END_MARK] != NULL)
        cout << "word: " << prefix << endl;
    for (int i = 0; i < END_MARK; ++i)
        if (node->child[i] != NULL)
            printAllWords(node->child[i], prefix + char('a' + i));
}


void Trie::printWords() const{
    printAllWords(m_Root, "");
}