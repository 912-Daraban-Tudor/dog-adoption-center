#pragma once
#include <vector>
#include "../domain/dog.h"

class AdoptionList {
protected:
    std::vector<Dog> dogs;
    std::string filename;

public:
    virtual ~AdoptionList() = default;
    virtual void add(const Dog& dog);
    virtual void saveToFile() const = 0;
    virtual void openFile() const = 0;

    void setFilename(const std::string& fName);
    std::vector<Dog> getAll() const;
};
