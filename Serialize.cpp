#include "Serialize.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

void serialize(){
    vector<ListNode*> nodes;
    vector<int> randIndicies;
    try{
        ifstream input("inlet.in");
        if(!input.is_open()) {
            throw runtime_error("Error: failed to open inlet.in");
        }
        string line;
        int lineCounter = 0;
        while(getline(input, line)){
            size_t semicolumnIndex = line.rfind(";");
            if(semicolumnIndex == string::npos) {
                throw runtime_error("Error: line #" + to_string(lineCounter) + " is missing ;");
            }
            string data = line.substr(0, semicolumnIndex);
            int randomIndex = stoi(line.substr(semicolumnIndex + 1));
            ListNode *node = new ListNode();
            node->data = data;
            nodes.push_back(node);
            randIndicies.push_back(randomIndex);
            ++lineCounter;
        }
        ofstream output("outlet.out", ios::binary);
        if(!output.is_open()) {
            throw runtime_error("Error: failed to open outlet.out");
        }
        int nodeCount = nodes.size();
        output.write(reinterpret_cast<char*>(&nodeCount), sizeof(nodeCount));
        if(nodes.empty()){
            return;
        }
        linkNodes(nodes, randIndicies);
        unordered_map<ListNode*, int> map;
        for(size_t i = 0; i < nodes.size(); i++){
            map[nodes[i]] = i;
        }
        ListNode *head = nodes[0];
        ListNode *curr = head;
        while(curr != nullptr){
            int randomIndex = -1;
            if(curr->rand != nullptr){
                randomIndex = map[curr->rand];
            }
            int dataLength = curr->data.size();
            output.write(reinterpret_cast<char*>(&dataLength), sizeof(dataLength));
            output.write(curr->data.data(), dataLength);
            output.write(reinterpret_cast<char*>(&randomIndex),sizeof(randomIndex));
            curr = curr->next;
        }
        freeListMemory(head);
    } catch(const exception &e){
        for(ListNode *node : nodes){
            delete node;
        }
        cerr << e.what() << endl;
        return;
    }
}