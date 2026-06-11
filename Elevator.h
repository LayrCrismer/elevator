
#ifndef ELEVATOR_ELEVATOR_H
#define ELEVATOR_ELEVATOR_H
#include "List.h"


class Elevator {
private:
    int currentFloor;
    int totalFloors;
    List requests;
    List serviceOrder;

public:
    Elevator(int floors);
    void addRequest(Request req);
    void runSimulation();
    void printServiceOrder();
};

#endif //ELEVATOR_ELEVATOR_H