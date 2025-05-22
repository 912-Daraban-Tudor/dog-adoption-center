#include "AdminWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableWidgetItem>
#include <QMessageBox>
#include "DogDialog.h"

AdminWidget::AdminWidget(Service& service, QWidget* parent)
        : QWidget(parent), service(service) {
    mainLayout = new QVBoxLayout(this);
    table = new QTableWidget(this);
    table->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    table->horizontalHeader()->setStretchLastSection(true);
    table->setMinimumHeight(300);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    mainLayout->addWidget(table, 1);

    loadDogsFromService();
    initButtons();
    connectSignals();
}

void AdminWidget::initButtons() {
    addButton = new QPushButton("Add Dog", this);
    updateButton = new QPushButton("Update Selected", this);
    deleteButton = new QPushButton("Delete Selected", this);

    auto* buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(updateButton);
    buttonLayout->addWidget(deleteButton);

    mainLayout->addLayout(buttonLayout);  // ✅ FIXED: use addLayout, not addItem
}

void AdminWidget::connectSignals() {
    connect(addButton, &QPushButton::clicked, this, [this]() {
        DogDialog dialog(this);
        dialog.setWindowTitle("Add New Dog");

        if (dialog.exec() == QDialog::Accepted) {
            Dog dog = dialog.getDog();
            try {
                service.addDog(dog.getBreed(), dog.getName(), dog.getAge(), dog.getPhotograph());
                QMessageBox::information(this, "Success", "Dog added successfully.");
                refreshTable();
            } catch (const std::exception& e) {
                QMessageBox::critical(this, "Error", e.what());
            }
        }
    });

    connect(updateButton, &QPushButton::clicked, this, [this]() {
        int row = table->currentRow();
        if (row < 0) {
            QMessageBox::warning(this, "Update Failed", "No dog selected.");
            return;
        }

        QString breed = table->item(row, 0)->text();
        QString name = table->item(row, 1)->text();
        int age = table->item(row, 2)->text().toInt();
        QString photo = table->item(row, 3)->text();

        Dog currentDog(breed.toStdString(), name.toStdString(), age, photo.toStdString());

        DogDialog dialog(this);
        dialog.setWindowTitle("Update Dog");
        dialog.setInitialValues(currentDog, true);  // true = lock name + breed

        if (dialog.exec() == QDialog::Accepted) {
            Dog updated = dialog.getDog();
            try {
                service.updateDog(updated.getBreed(), updated.getName(), updated.getAge(), updated.getPhotograph());
                QMessageBox::information(this, "Updated", "Dog updated successfully.");
                refreshTable();
            } catch (const std::exception& e) {
                QMessageBox::critical(this, "Error", e.what());
            }
        }
    });

    connect(deleteButton, &QPushButton::clicked, this, &AdminWidget::deleteSelectedDog);
}

void AdminWidget::loadDogsFromService() {
    table->clear();
    auto dogs = service.getAllDogs();
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"Breed", "Name", "Age", "Photo"});
    table->setRowCount(static_cast<int>(dogs.size()));

    for (int row = 0; row < dogs.size(); ++row) {
        const Dog& d = dogs[row];
        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(d.getBreed())));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(d.getName())));
        table->setItem(row, 2, new QTableWidgetItem(QString::number(d.getAge())));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(d.getPhotograph())));
    }

    table->resizeColumnsToContents();
}

void AdminWidget::deleteSelectedDog() {
    int row = table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Delete Failed", "No dog selected.");
        return;
    }

    QString breed = table->item(row, 0)->text();
    QString name = table->item(row, 1)->text();

    try {
        service.removeDog(name.toStdString(), breed.toStdString());
        QMessageBox::information(this, "Deleted", "Dog removed successfully.");
        refreshTable();
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}

void AdminWidget::refreshTable() {
    table->clearContents();
    auto dogs = service.getAllDogs();
    table->setRowCount(static_cast<int>(dogs.size()));

    for (int row = 0; row < dogs.size(); ++row) {
        const Dog& d = dogs[row];
        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(d.getBreed())));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(d.getName())));
        table->setItem(row, 2, new QTableWidgetItem(QString::number(d.getAge())));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(d.getPhotograph())));
    }

    table->resizeColumnsToContents();
}
