#include "Request.h"

Request::Request() {
    id = 0;
    time = 0;
    startFloor = 0;
    destFloor = 0;
    isActive = false;
    inElevator = false;
    isCompleted = false;
}

Request::Request(int reqId, int reqTime, int start, int dest) {
    id = reqId;
    time = reqTime;
    startFloor = start;
    destFloor = dest;
    isActive = false;
    inElevator = false;
    isCompleted = false;
}

int Request::getId() { return id; }
int Request::getTime() { return time; }
int Request::getStartFloor() { return startFloor; }
int Request::getDestFloor() { return destFloor; }

bool Request::getIsActive() { return isActive; }
void Request::setIsActive(bool state) { isActive = state; }

bool Request::getInElevator() { return inElevator; }
void Request::setInElevator(bool state) { inElevator = state; }

bool Request::getIsCompleted() { return isCompleted; }
void Request::setIsCompleted(bool state) { isCompleted = state; }