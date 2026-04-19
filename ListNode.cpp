#include "ListNode.h"
#include <vector>
using namespace std;

void freeListMemory(ListNode *head) {
    if(head == nullptr) {
        return;
    }
    ListNode *curr = head;
    while(curr != nullptr) {
        ListNode *next = curr->next;
        delete curr;
        curr = next;
    }
}

void linkNodes(vector<ListNode*> &nodes, vector<int> &randIndicies) {
    for(size_t i = 0; i < nodes.size(); i++) {
        if(i > 0){
            nodes[i]->prev = nodes[i-1];
        }
        if(i < nodes.size()-1){
            nodes[i]->next = nodes[i+1];
        }
        if(randIndicies[i] != -1){
            nodes[i]->rand = nodes[randIndicies[i]];
        }
    }
}
