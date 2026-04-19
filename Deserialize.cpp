#include "Deserialize.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

ListNode *deserialize() {
    vector<ListNode*> nodes;
    vector<int> randIndicies;
    try{
        ifstream input("outlet.out", ios::binary);
        if(!input.is_open()) {
            throw runtime_error("Error: failed to open outlet.out");
        }
        int nodeCount = 0;
        input.read(reinterpret_cast<char*>(&nodeCount), sizeof(nodeCount));
        for(int i = 0; i < nodeCount; i++){
            ListNode* node = new ListNode();
            int dataLength;
            input.read(reinterpret_cast<char*>(&dataLength), sizeof(dataLength));
            node->data.resize(dataLength);
            input.read(&node->data[0], dataLength);
            int randomIndex;
            input.read(reinterpret_cast<char*>(&randomIndex), sizeof(randomIndex));
            nodes.push_back(node);
            randIndicies.push_back(randomIndex);
        }
        if(nodes.empty()){
            return nullptr;
        }
        if((int)nodes.size() != nodeCount) {
            throw runtime_error("Error: expected " + to_string(nodeCount) + " nodes but received " + to_string(nodes.size()));
        }
        linkNodes(nodes, randIndicies);
        ListNode *head = nodes[0];
        return head;
    }catch (const exception& e) {
        for(ListNode *node : nodes) {
            delete node;
        }
        cerr << e.what() << endl;
        return nullptr;
    }
}