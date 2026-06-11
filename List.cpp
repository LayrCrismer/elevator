#include "List.h"

List::List() {
    head = nullptr;
    tail = nullptr;
    size = 0;
}

List::~List() {
    clear();
}

void List::add(Request req) {
    Node* newNode = new Node(req);
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        tail->setNext(newNode);
        tail = newNode;
    }
    size++;
}

Request& List::get(int index) {
    // Генерация исключения при выходе за границы динамической структуры
    if (index < 0 || index >= size) {
        throw std::out_of_range("Ошибка: Индекс выходит за границы списка заявок.");
    }
    Node* current = head;
    for (int i = 0; i < index; i++) {
        current = current->getNext();
    }
    return current->getData();
}

int List::getSize() {
    return size;
}

void List::clear() {
    // Ключевой алгоритм: безопасное удаление всех узлов односвязного списка
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->getNext();
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}