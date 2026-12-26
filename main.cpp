#include "TrieTreeMethods.cpp"
#include <iostream>
using namespace std;

int main(){
    Trie a;
    a.insertWord("helloword");
    a.insertWord("goplayyourself");
    a.printWords();
    cout << a.deleteWord("goplayyourself");
    a.printWords();
}