#include <bits/stdc++.h>
using namespace std;

class TrieNode {
    public:
      char data;
      TrieNode* children[26];
      bool isTerminal;

      TrieNode(char ch){
        data = ch;
        for(int i=0;i<26;i++){
            children[i] = NULL;
        }
        isTerminal = false;
      }
};

class trie{
    public:
     TrieNode* root;
     
     trie () {
        root = new TrieNode('\0');
     }
      
     void insertUtil(TrieNode* root,string word){
        //base case
        if(word.length() == 0){
            root->isTerminal = true;
            return; 
        }

        //assuming word will be CAPS , else - a
        int index = word[0] - 'A';
        TrieNode* child;
        
        //present
        if(root->children[index] != NULL){
            child = root->children[index];
        }else{
            //absent
            child = new TrieNode(word[0]);
            root->children[index] = child;
        }

        // RR
        insertUtil(child,word.substr(1));
     } 

     void insertWord(string word){
        insertUtil(root,word);
     }


     bool searchUtil(TrieNode* root,string word){
        //base case
        if(word.length() == 0){
            return root->isTerminal; 
        }

        //assuming word will be CAPS , else - a
        int index = word[0] - 'A';
        TrieNode* child;
        
        //present
        if(root->children[index] != NULL){
            child = root->children[index];
        }else{
            //absent
            return false;
        }

        // RR
        return searchUtil(child,word.substr(1));
     } 

     bool searchWord(string word){
        return searchUtil(root,word);
     }


     void removeUtil(TrieNode* curr, string word, int index) {
        if(index == word.length()) {
            curr->isTerminal = false; // unmark the end
            return;
        }

        char ch = word[index];
        TrieNode* child = curr->children[ch - 'A'];

        if(child == NULL) return; // word doesn't exist

        removeUtil(child, word, index + 1);

        // backtrack & cleanup
        bool shouldDelete = true;
        for(int i = 0; i < 26; i++) {
            if(child->children[i] != NULL) {
                shouldDelete = false;
                break;
            }
        }

        if(!child->isTerminal && shouldDelete) {
            delete child;
            curr->children[ch - 'A'] = NULL;
        }
     }

     void removeWord(string word) {
        removeUtil(root, word, 0);
     }    

};

int main () {

    trie* t = new trie();

    t->insertWord("ABC");
    t->insertWord("DO");
    t->insertWord("TIME");
    t->insertWord("ARE");
    t->insertWord("DIE");
    t->insertWord("TIE");

    cout<<"present or not  " <<t->searchWord("TIM") <<endl;

    return 0;
}


/*  structure of the data
(root)
├── A
│   ├── B
│   │   └── C [✓]
│   └── R
│       └── E [✓]
├── D
│   ├── O [✓]
│   └── I
│       └── E [✓]
└── T
    ├── I
    │   ├── M
    │   │   └── E [✓]
    │   └── E [✓]

*/