#include "Elevator.h"
#include <iostream>

Elevator::Elevator(int floors) {
    currentFloor = 1;
    totalFloors = floors;
}

void Elevator::addRequest(Request req) {
    requests.add(req);
}

void Elevator::runSimulation() {
    int currentTime = 0;
    int completedCount = 0;
    int totalRequests = requests.getSize();

    // Основной цикл симуляции: работает до выполнения всех заявок
    while (completedCount < totalRequests) {
        bool moved = false;
        int targetFloor = -1;
        int earliestTime = -1;
        int targetReqIndex = -1;

        // Шаг 1: Активация заявок, если текущее время достигло времени вызова
        for (int i = 0; i < requests.getSize(); i++) {
            if (!requests.get(i).getIsCompleted() && !requests.get(i).getInElevator()) {
                if (requests.get(i).getTime() <= currentTime) {
                    requests.get(i).setIsActive(true);
                }
            }
        }

        // Шаг 2: Определение целевого этажа. Приоритет 1 - высадка пассажиров в лифте
        for (int i = 0; i < requests.getSize(); i++) {
            if (!requests.get(i).getIsCompleted() && requests.get(i).getInElevator()) {
                targetFloor = requests.get(i).getDestFloor();
                targetReqIndex = i;
                break;
            }
        }

        // Приоритет 2 - если лифт пуст, едем к первой активной заявке
        if (targetFloor == -1) {
            for (int i = 0; i < requests.getSize(); i++) {
                if (requests.get(i).getIsActive() && !requests.get(i).getIsCompleted()) {
                    targetFloor = requests.get(i).getStartFloor();
                    targetReqIndex = i;
                    break;
                }
            }
        }

        // Приоритет 3 - если активных заявок нет, перематываем время до ближайшей будущей заявки
        if (targetFloor == -1) {
            for (int i = 0; i < requests.getSize(); i++) {
                if (!requests.get(i).getIsCompleted()) {
                    if (earliestTime == -1 || requests.get(i).getTime() < earliestTime) {
                        earliestTime = requests.get(i).getTime();
                    }
                }
            }
            if (earliestTime > currentTime) {
                currentTime = earliestTime;
                continue; // Пропускаем движение и переходим к следующему шагу времени
            }
        }

        // Шаг 3: Движение лифта к целевому этажу (занимает 1 единицу времени на 1 этаж)
        if (targetFloor != -1) {
            if (currentFloor < targetFloor) {
                currentFloor++;
                currentTime++;
                moved = true;
            } else if (currentFloor > targetFloor) {
                currentFloor--;
                currentTime++;
                moved = true;
            }
        }

        // Шаг 4: Посадка пассажиров. Подбираем целевого или попутных пассажиров
        for (int i = 0; i < requests.getSize(); i++) {
            if (requests.get(i).getIsActive() && !requests.get(i).getIsCompleted() && !requests.get(i).getInElevator()) {
                if (requests.get(i).getStartFloor() == currentFloor) {
                    bool canPickUp = false;
                    if (targetFloor == -1 || targetFloor == currentFloor) {
                        canPickUp = true;
                    } else {
                        // Проверка направления для попутного подбора
                        int dirElevator = (targetFloor > currentFloor) ? 1 : -1;
                        int dirRequest = (requests.get(i).getDestFloor() > requests.get(i).getStartFloor()) ? 1 : -1;
                        if (dirElevator == dirRequest) {
                            canPickUp = true;
                        }
                    }
                    
                    if (canPickUp || i == targetReqIndex) {
                        requests.get(i).setInElevator(true);
                    }
                }
            }
        }

        // Шаг 5: Высадка пассажиров на их этажах назначения
        for (int i = 0; i < requests.getSize(); i++) {
            if (requests.get(i).getInElevator() && requests.get(i).getDestFloor() == currentFloor) {
                requests.get(i).setInElevator(false);
                requests.get(i).setIsCompleted(true);
                serviceOrder.add(requests.get(i)); // Сохраняем в историю обслуживания
                completedCount++;
            }
        }
        
        // Ожидание на этаже, если лифт достиг цели, но ничего не сделал
        if (!moved && targetFloor == currentFloor) {
            currentTime++;
        }
    }
}

void Elevator::printServiceOrder() {
    std::cout << "\nПорядок обслуживания заявок (ID): ";
    for (int i = 0; i < serviceOrder.getSize(); i++) {
        std::cout << serviceOrder.get(i).getId() << " ";
    }
    std::cout << "\n";
}