#pragma once
#include <string>
#include "../domain/dog.h"
#include "Exceptions.h"

class DogValidator {
public:
    void validate(const Dog& dog);
};
