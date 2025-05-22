#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include "../service/service.h"

class AdminWidget : public QWidget {
Q_OBJECT

private:
    QTableWidget* table;
    Service& service;  // hold a reference

    void loadDogsFromService();

public:
    AdminWidget(Service& service, QWidget* parent = nullptr);
};