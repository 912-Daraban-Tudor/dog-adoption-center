#pragma once
#include <vector>
#include "../domain/dog.h"

class FileRepository {
private:
    std::vector<Dog> dogs;
    std::string filename;

    void loadFromFile();
    void saveToFile() const;
    int findDogIndex(const std::string& name, const std::string& breed) const;

public:
    explicit FileRepository(const std::string& filename);

    void addDog(const Dog& dog);          // throws if duplicate
    void removeDog(const std::string& name, const std::string& breed);  // throws if not found
    void updateDog(const Dog& dog);       // throws if not found

    std::vector<Dog> getAll() const;
};
