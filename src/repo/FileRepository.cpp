#include "FileRepository.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <sstream>
#include <filesystem>
#include "../domain/Exceptions.h"

FileRepository::FileRepository(const std::string& filename) : filename(filename) {
    loadFromFile();
}
void FileRepository::loadFromFile() {
    dogs.clear();
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "[ERROR] Could not open file: " << filename << "\n";
        std::cerr << "[DEBUG] Current working directory: " << std::filesystem::current_path() << "\n";
        return;
    }

    std::string line;
    while (std::getline(in, line)) {
        std::istringstream iss(line);
        std::string breed, name, ageStr, photo;
        int age;

        if (std::getline(iss, breed, ',') &&
            std::getline(iss, name, ',') &&
            std::getline(iss, ageStr, ',') &&
            std::getline(iss, photo, ',')) {
            try {
                age = std::stoi(ageStr);
                dogs.emplace_back(breed, name, age, photo);
            } catch (const std::invalid_argument& e) {
                std::cerr << "[WARN] Invalid age: " << ageStr << " in line: " << line << std::endl;
            }
        } else {
            std::cerr << "[WARN] Malformed line: " << line << std::endl;
        }
    }
}


void FileRepository::saveToFile() const {
    std::ofstream out(filename);
    for (const Dog& d : dogs) {
        out << d;
    }
    out.close();
}

int FileRepository::findDogIndex(const std::string& name, const std::string& breed) const {
    auto it = std::find_if(dogs.begin(), dogs.end(), [&](const Dog& d) {
        return d.getName() == name && d.getBreed() == breed;
    });

    if (it == dogs.end())
        return -1;

    return static_cast<int>(std::distance(dogs.begin(), it));
}

void FileRepository::addDog(const Dog& dog) {
    if (findDogIndex(dog.getName(), dog.getBreed()) != -1)
        throw RepositoryException("Dog already exists.");

    dogs.push_back(dog);
    saveToFile();
}

void FileRepository::removeDog(const std::string& name, const std::string& breed) {
    int index = findDogIndex(name, breed);
    if (index == -1)
        throw RepositoryException("Dog not found.");

    dogs.erase(dogs.begin() + index);
    saveToFile();
}

void FileRepository::updateDog(const Dog& dog) {
    int index = findDogIndex(dog.getName(), dog.getBreed());
    if (index == -1)
        throw RepositoryException("Dog not found.");

    dogs[index] = dog;
    saveToFile();
}

std::vector<Dog> FileRepository::getAll() const {
    return dogs;
}
