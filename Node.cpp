#include "Node.h"

Node::Node(Request req) : data(req), next(nullptr) {}

Request& Node::getData() {
    return data;
}

Node* Node::getNext() {
    return next;
}

void Node::setNext(Node* n) {
    next = n;
}