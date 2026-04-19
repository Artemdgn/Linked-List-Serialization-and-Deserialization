#pragma once
#include <string>
#include <vector>

struct ListNode {
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;
    std::string data;
};

void freeListMemory(ListNode *head);
void linkNodes(std::vector<ListNode*> &nodes, std::vector<int> &randIndicies);