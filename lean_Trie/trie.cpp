#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define endl '\n'

// Problem Statement
/*



*/

// Small Observations
/*



*/

// Thoughts
/*



*/


class TrieNode {
    public:
    TrieNode* children[26];
    bool isLeaf;
    TrieNode(){
        isLeaf = false;
        for(int i=0;i<26;i++){
            children[i] = nullptr;
        }
    }
    void insert(TrieNode* root, const string &str){
        TrieNode* curr = root;
        for(char c : str){
            int index = c - 'a';
            if(curr->children[index] == nullptr){
                curr->children[index] = new TrieNode();
            }
            curr = curr->children[index];
        }
        curr->isLeaf = true;
    }
    bool search(TrieNode* root, const string& str){
        TrieNode* curr = root;
        for(char c: str){
            int index = c - 'a';
            if(curr->children[index] == nullptr) return false;
            curr = curr->children[index];
        }
        return curr->isLeaf;
    }
    bool isPrefix(TrieNode* root, const string& prefix){
        TrieNode* curr = root;
        for(char c: prefix){
            int index = c - 'a';
            if(curr->children[index] == nullptr) return false;
            curr = curr->children[index];
        }
        return true;
    }
};


void solve() {

    TrieNode* root = new TrieNode();
    root->insert(root, "hello");
    root->insert(root, "world");
    root->insert(root, "orl");
    auto printSearch = [&](const string& s) {
        cout << "Word \"" << s << "\": "
            << (root->search(root, s) ? "FOUND" : "NOT FOUND")
            << endl;
    };

    auto printPrefix = [&](const string& s) {
        cout << "Prefix \"" << s << "\": "
            << (root->isPrefix(root, s) ? "EXISTS" : "DOES NOT EXIST")
            << endl;
    };

    printSearch("owo");
    printSearch("rld");
    printSearch("orl");

    printPrefix("hel");
    printPrefix("inl");
    printPrefix("worlf");

}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}