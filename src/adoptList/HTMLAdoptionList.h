#pragma once
#include "AdoptionList.h"

class HTMLAdoptionList : public AdoptionList {
public:
    void saveToFile() const override;
    void openFile() const override;
};
