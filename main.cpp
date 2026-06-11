#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <stdexcept>
#include <string>
#include "Elevator.h"
#include "Request.h"

// Функция для защиты от некорректного ввода
int getValidIntInput() {
    int value;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Некорректный ввод. Пожалуйста, введите целое число: ";
    }
    return value;
}

int main() {
    std::srand(static_cast<unsigned>(std::time(0)));

    std::cout << "Количество этажей в здании: ";
    int totalFloors = getValidIntInput();

    while (true) {
        try {
            Elevator elevator(totalFloors);

            std::cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n";
            std::cout << "1. Ввести заявки через консоль\n";
            std::cout << "2. Загрузить заявки из файла\n";
            std::cout << "3. Сгенерировать случайные заявки\n";
            std::cout << "0. Выход из программы\n";
            std::cout << "Выберите действие: ";

            int choice = getValidIntInput();

            if (choice == 0) {
                std::cout << "Завершение работы программы.\n";
                break;
            }

            if (choice == 1) {
                std::cout << "Количество заявок: ";
                int n = getValidIntInput();
                std::cout << "Введите заявки (Время Этаж_посадки Этаж_назначения):\n";
                for (int i = 0; i < n; i++) {
                    int t = getValidIntInput();
                    int start = getValidIntInput();
                    int dest = getValidIntInput();

                    // Валидация этажей
                    if (start < 1 || dest < 1 || start > totalFloors || dest > totalFloors) {
                        throw std::invalid_argument("Этаж не может быть меньше 1 или больше количества этажей.");
                    }
                    if (start == dest) {
                        throw std::invalid_argument("Этаж посадки и назначения не могут совпадать.");
                    }
                    elevator.addRequest(Request(i + 1, t, start, dest));
                }
            } else if (choice == 2) {
                std::string filename;
                std::cout << "Имя файла: ";
                std::cin >> filename;
                std::ifstream file(filename);

                // Проверка на успешное открытие файла с генерацией исключения
                if (!file.is_open()) {
                    throw std::runtime_error("Не удалось открыть файл: " + filename);
                }

                int n;
                if (!(file >> n)) {
                    throw std::runtime_error("Неверный формат данных в файле.");
                }

                for (int i = 0; i < n; i++) {
                    int t, start, dest;
                    file >> t >> start >> dest;
                    elevator.addRequest(Request(i + 1, t, start, dest));
                }
                file.close();
                std::cout << "Данные из файла успешно загружены.\n";

            } else if (choice == 3) {
                std::cout << "Количество случайных заявок: ";
                int n = getValidIntInput();
                for (int i = 0; i < n; i++) {
                    int t = std::rand() % 20;
                    int start = (std::rand() % totalFloors) + 1;
                    int dest = (std::rand() % totalFloors) + 1;
                    while (start == dest) {
                        dest = (std::rand() % totalFloors) + 1;
                    }
                    elevator.addRequest(Request(i + 1, t, start, dest));
                    std::cout << "Сгенерирована заявка " << i + 1 << ": время " << t << ", этаж " << start << " -> " << dest << "\n";
                }
            } else {
                std::cout << "Неверный выбор. Попробуйте снова.\n";
                continue;
            }

            std::cout << "\nЗапуск симуляции...\n";
            elevator.runSimulation();
            elevator.printServiceOrder();

        } catch (const std::exception& e) {
            // Перехват всех исключений (стандартных и собственных)
            std::cerr << "\n[ОШИБКА] " << e.what() << "\nПожалуйста, повторите операцию.\n";

            // Очистка потока ввода на случай сбоя
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    return 0;
}