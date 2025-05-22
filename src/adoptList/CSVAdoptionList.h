#pragma once
#include "AdoptionList.h"

class CSVAdoptionList : public AdoptionList {
public:
    void saveToFile() const override;
    void openFile() const override;
};
