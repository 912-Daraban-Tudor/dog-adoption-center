#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QMessageBox>
#include "DogDialog.h"
#include <QHeaderView>
#include "../service/service.h"

class AdminWidget : public QWidget {
Q_OBJECT

private:
    QTableWidget* table;
    Service& service;  // hold a reference
    QPushButton* addButton;
    QPushButton* updateButton;
    QPushButton* deleteButton;
    QVBoxLayout* mainLayout = nullptr;

    void initButtons();
    void connectSignals();
    void refreshTable();
    void deleteSelectedDog();

    void loadDogsFromService();

public:
    AdminWidget(Service& service, QWidget* parent = nullptr);
};