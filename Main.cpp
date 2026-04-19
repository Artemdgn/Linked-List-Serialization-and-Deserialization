#include "Serialize.h"
#include "Deserialize.h"
#include <cassert>
#include <iostream>
#include <fstream>
using namespace std;

void writeInlet(const string& content) {
    ofstream inlet("inlet.in");
    inlet << content;
    inlet.close();
}

void testBasic() {
    writeInlet("apple;2\nbanana;-1\ncarrot;1\n");
    serialize();
    ListNode *head = deserialize();
    assert(head != nullptr);
    assert(head->data == "apple");
    assert(head->rand == head->next->next);
    assert(head->next->data == "banana");
    assert(head->next->rand == nullptr);
    assert(head->next->next->data == "carrot");
    assert(head->next->next->rand == head->next);
    assert(head->next->next->next == nullptr);
    assert(head->prev == nullptr);
    assert(head->next->prev == head);
    freeListMemory(head);
    cout << "testBasic passed" << endl;
}


void testSingleNode() {
    writeInlet("hello;-1\n");
    serialize();
    ListNode *head = deserialize();
    assert(head != nullptr);
    assert(head->data == "hello");
    assert(head->rand == nullptr);
    assert(head->prev == nullptr);
    assert(head->next == nullptr);
    freeListMemory(head);
    cout << "testSingleNode passed" << endl;
}

void testRandPointsToItself() {
    writeInlet("solo;0\n");
    serialize();
    ListNode *head = deserialize();
    assert(head != nullptr);
    assert(head->data == "solo");
    assert(head->rand == head);
    freeListMemory(head);
    cout << "testRandPointsToItself passed" << endl;
}

void testDataWithSpaces() {
    writeInlet("hello world;-1\nhi there;0\n");
    serialize();
    ListNode *head = deserialize();
    assert(head != nullptr);
    assert(head->data == "hello world");
    assert(head->next->data == "hi there");
    assert(head->next->rand == head);
    freeListMemory(head);
    cout << "testDataWithSpaces passed" << endl;
}

void testDataWithSemicolon() {
    writeInlet("hel;lo;-1\nworld;0\n");
    serialize();
    ListNode *head = deserialize();
    assert(head != nullptr);
    assert(head->data == "hel;lo");
    assert(head->next->data == "world");
    freeListMemory(head);
    cout << "testDataWithSemicolon passed" << endl;
}

void testMalformedLine() {
    writeInlet("apple\nbanana;-1\n");
    serialize();
    cout << "testMalformedLine passed" << endl;
}

void testMissingInletFile() {
    remove("inlet.in");
    serialize();
    cout << "testMissingInletFile passed" << endl;
}

void testMissingOutletFile() {
    remove("outlet.out");
    ListNode *head = deserialize();
    assert(head == nullptr);
    cout << "testMissingOutletFile passed" << endl;
}

void testPrevPointers() {
    writeInlet("a;-1\nb;-1\nc;-1\n");
    serialize();
    ListNode *head = deserialize();
    assert(head->prev == nullptr);
    assert(head->next->prev == head);
    assert(head->next->next->prev == head->next);
    freeListMemory(head);
    cout << "testPrevPointers passed" << endl;
}

int main() {
    testBasic();
    testSingleNode();
    testRandPointsToItself();
    testDataWithSpaces();
    testDataWithSemicolon();
    testMalformedLine();
    testMissingInletFile();
    testMissingOutletFile();
    testPrevPointers();
    return 0;
}
