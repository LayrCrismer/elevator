
#ifndef ELEVATOR_REQUEST_H
#define ELEVATOR_REQUEST_H

class Request {
private:
    int id;
    int time;
    int startFloor;
    int destFloor;
    bool isActive;     // Заявка активна (время подошло)
    bool inElevator;   // Пассажир в лифте
    bool isCompleted;  // Пассажир доставлен

public:
    Request();
    Request(int reqId, int reqTime, int start, int dest);

    int getId();
    int getTime();
    int getStartFloor();
    int getDestFloor();

    bool getIsActive();
    void setIsActive(bool state);

    bool getInElevator();
    void setInElevator(bool state);

    bool getIsCompleted();
    void setIsCompleted(bool state);
};

#endif //ELEVATOR_REQUEST_H