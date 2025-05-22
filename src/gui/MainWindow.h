#pragma once
#include <QWidget>
#include <QPushButton>
#include "AdminWidget.h"

class MainWindow : public QWidget {
    Q_OBJECT

public:
    MainWindow(Service& service, QWidget* parent = nullptr);
};
