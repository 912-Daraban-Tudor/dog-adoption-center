#include "console.h"
#include <iostream>
#include <algorithm>

Console::Console(Service& service) : service(service) {}

void Console::printMenu() {
    std::cout << "\nSelect mode:\n";
    std::cout << "1. Administrator mode\n";
    std::cout << "2. User mode\n";
    std::cout << "0. Exit\n";
}

void Console::run() {
    int option;
    do {
        printMenu();
        std::cout << ">> ";
        std::cin >> option;
        std::cin.ignore();

        switch (option) {
            case 1: runAdminMode(); break;
            case 2: runUserMode(); break;
            case 0: std::cout << "Program was stopped!\n"; break;
            default: std::cout << "Invalid option!\n";
        }
    } while (option != 0);
}

void Console::runAdminMode() {
    while (true) {
        std::cout << "\nAdmin Menu:\n";
        std::cout << "1. Add dog\n2. Delete dog\n3. Update dog\n4. List all dogs\n0. Back\n>> ";
        int cmd;
        std::cin >> cmd;
        std::cin.ignore();

        if (cmd == 0) return;

        std::string breed, name, photo;
        int age;

        try {
            switch (cmd) {
                case 1:
                    std::cout << "Breed: "; std::getline(std::cin, breed);
                    std::cout << "Name: "; std::getline(std::cin, name);
                    std::cout << "Age: "; std::cin >> age; std::cin.ignore();
                    std::cout << "Photo URL: "; std::getline(std::cin, photo);

                    service.addDog(breed, name, age, photo);
                    std::cout << "Dog added.\n";
                    break;

                case 2:
                    std::cout << "Breed: "; std::getline(std::cin, breed);
                    std::cout << "Name: "; std::getline(std::cin, name);

                    service.removeDog(name, breed);
                    std::cout << "Dog removed.\n";
                    break;

                case 3:
                    std::cout << "Breed: "; std::getline(std::cin, breed);
                    std::cout << "Name: "; std::getline(std::cin, name);
                    std::cout << "Updated Age: "; std::cin >> age; std::cin.ignore();
                    std::cout << "Updated Photo URL: "; std::getline(std::cin, photo);

                    service.updateDog(breed, name, age, photo);
                    std::cout << "Dog updated.\n";
                    break;

                case 4:
                    showAllDogs();
                    break;

                default:
                    std::cout << "Invalid command.\n";
            }
        } catch (const std::exception& e) {
            std::cout << e.what() << "\n";
        }
    }
}

void Console::showAllDogs() {
    const auto& dogs = service.getAllDogs();
    if (dogs.empty()) {
        std::cout << "No dogs in shelter.\n";
        return;
    }

    for (const auto& d : dogs)
        std::cout << d.toString() << "\n";
}

void Console::runUserMode() {
    while (true) {
        std::cout << "\nUser Menu:\n";
        std::cout << "1. Browse all dogs\n2. Filter dogs\n3. See adoption list\n4. Open adoption list file\n0. Back\n>> ";
        int cmd;
        std::cin >> cmd;
        std::cin.ignore();

        if (cmd == 0) return;

        switch (cmd) {
            case 1:
                browseDogs(service.getAllDogs());
                break;
            case 2: {
                std::string breed;
                int maxAge;
                std::cout << "Breed (empty for all): "; std::getline(std::cin, breed);
                std::cout << "Max age: "; std::cin >> maxAge; std::cin.ignore();
                auto filtered = service.getDogsByBreedAndAge(breed, maxAge);
                browseDogs(filtered);
                break;
            }
            case 3: {
                const auto& list = service.getAdoptionList();
                if (list.empty())
                    std::cout << "No adopted dogs yet.\n";
                else {
                    std::cout << "Adopted dogs:\n";
                    for (const auto& d : list)
                        std::cout << d.toString() << "\n";
                }
                break;
            }
            case 4:
                service.openAdoptionListFile();
                break;
            default:
                std::cout << "Invalid command.\n";
        }
    }
}

void Console::browseDogs(std::vector<Dog> dogs) {
    if (dogs.empty()) {
        std::cout << "No dogs available.\n";
        return;
    }

    int index = 0;
    while (!dogs.empty()) {
        if (index >= dogs.size()) index = 0;

        const Dog& d = dogs[index];
        std::cout << "\n" << d.toString() << "\n";

        std::cout << "Options: 1 - Adopt | 2 - Next | 3 - See Photo | 0 - Exit\n>> ";
        int choice;
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 1) {
            const auto& adopted = service.getAdoptionList();
            bool alreadyAdopted = std::any_of(adopted.begin(), adopted.end(),
                                              [&](const Dog& ad) { return ad == d; });

            if (alreadyAdopted) {
                std::cout << "You have already adopted this dog!\n";
                index = (index + 1) % dogs.size();
                continue;
            }

            service.adoptDog(d);
            std::cout << "Dog adopted!\n";
            dogs.erase(dogs.begin() + index);
            if (dogs.empty()) {
                std::cout << "No more dogs to browse.\n";
                break;
            }
            continue;
        } else if (choice == 2) {
            index = (index + 1) % dogs.size();
        } else if (choice == 3) {
            service.openLink(d.getPhotograph());
        } else if (choice == 0) {
            break;
        } else {
            std::cout << "Invalid option.\n";
        }
    }
}
