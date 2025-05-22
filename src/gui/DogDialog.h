#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include "../domain/dog.h"

class DogDialog : public QDialog {
    Q_OBJECT

private:
    QLineEdit* breedEdit;
    QLineEdit* nameEdit;
    QSpinBox* ageSpin;
    QLineEdit* photoEdit;
    QPushButton* confirmButton;

public:
    explicit DogDialog(QWidget* parent = nullptr);
    Dog getDog() const;

    void setInitialValues(const Dog& dog, bool lockIdentityFields = true);  // Used for update dialog
};
