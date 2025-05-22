#pragma once
#include "../service/service.h"

class Console {
private:
    Service& service;

    void runAdminMode();
    void runUserMode();
    void showAllDogs();
    void browseDogs(std::vector<Dog> dogs);
    void printMenu();

public:
    Console(Service& service);
    void run();
};
