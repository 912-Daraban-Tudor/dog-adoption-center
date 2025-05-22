#include "DogDialog.h"
#include <QVBoxLayout>
#include <QFormLayout>

DogDialog::DogDialog(QWidget* parent) : QDialog(parent) {
    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout;

    breedEdit = new QLineEdit(this);
    nameEdit = new QLineEdit(this);
    ageSpin = new QSpinBox(this);
    ageSpin->setRange(0, 100);
    photoEdit = new QLineEdit(this);

    form->addRow("Breed:", breedEdit);
    form->addRow("Name:", nameEdit);
    form->addRow("Age:", ageSpin);
    form->addRow("Photo URL:", photoEdit);

    layout->addLayout(form);

    confirmButton = new QPushButton("Add", this);
    layout->addWidget(confirmButton);

    connect(confirmButton, &QPushButton::clicked, this, &DogDialog::accept);
}

Dog DogDialog::getDog() const {
    return Dog(
            breedEdit->text().toStdString(),
            nameEdit->text().toStdString(),
            ageSpin->value(),
            photoEdit->text().toStdString()
    );
}

void DogDialog::setInitialValues(const Dog& dog, bool lockIdentityFields) {
    breedEdit->setText(QString::fromStdString(dog.getBreed()));
    nameEdit->setText(QString::fromStdString(dog.getName()));
    ageSpin->setValue(dog.getAge());
    photoEdit->setText(QString::fromStdString(dog.getPhotograph()));

    // Disable name and breed if we're in update mode
    breedEdit->setDisabled(lockIdentityFields);
    nameEdit->setDisabled(lockIdentityFields);
}
