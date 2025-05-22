#include "AdoptionList.h"

void AdoptionList::add(const Dog& dog) {
    dogs.push_back(dog);
}

void AdoptionList::setFilename(const std::string& fName) {
    filename = fName;
}

std::vector<Dog> AdoptionList::getAll() const {
    return dogs;
}
