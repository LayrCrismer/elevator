
#ifndef ELEVATOR_LIST_H
#define ELEVATOR_LIST_H
#include "Node.h"
#include <stdexcept>


class List {
private:
    Node* head;
    Node* tail;
    int size;

public:
    List();
    ~List();

    // Запрет копирования и присваивания для предотвращения двойного удаления памяти
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    void add(Request req);
    Request& get(int index);
    int getSize();
    void clear();
};

#endif //ELEVATOR_LIST_H