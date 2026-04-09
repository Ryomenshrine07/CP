#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*
We are given an arraya and an linked list:

    => 1. Arrays of elemetns
    => 2. Linked List of elements

    => Remove all the elemets from the linkedlist that are also present in given array


*/

// Small Observations
/*

    All elements are unique
    At least 1 size of linked list will be made at the end


*/

// Thoughts
/*

    1. We will maintain an frequency map of array elements
    2. We will build the linked list from start with the elemetns that are not present in both the 
       linkedlist and the array



*/

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};


ListNode* buildSLL(const vector<int>& arr) {
    if (arr.empty()) return nullptr;
    ListNode* head = new ListNode(arr[0]);
    ListNode* curr = head;
    for (size_t i = 1; i < arr.size(); ++i) {
        curr->next = new ListNode(arr[i]);
        curr = curr->next;
    }
    return head;
}

void solve() {
    int t;cin>>t;
    while(t--){
        int n,m;cin>>n>>m;;
        vector<int> a(n);
        vector<int> ll (m);
        for(int i=0;i<n;i++) cin>>a[i];
        for(int i=0;i<m;i++) cin>>ll[i];
        ListNode* head = buildSLL(ll);
        
        unordered_map<int, int> mpp;
        for(auto &num : a) mpp[num]++;
        
        ListNode* dummy = new ListNode(-1);
        ListNode* temp = dummy;
        while(head){
            if(mpp.find(head->val) == mpp.end()){
                temp->next = new ListNode(head->val);
                temp = temp->next;
            }
            head = head->next;
        }
        dummy = dummy->next;
        while(dummy){
            cout<<dummy->val<<" ";
            dummy = dummy->next;
        }
        cout<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}