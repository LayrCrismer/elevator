
#ifndef ELEVATOR_NODE_H
#define ELEVATOR_NODE_H
#include "Request.h"

class Node {
private:
    Request data;
    Node* next;

public:
    Node(Request req);
    Request& getData();
    Node* getNext();
    void setNext(Node* n);
};

#endif //ELEVATOR_NODE_H