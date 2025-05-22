#pragma once
#include <QWidget>
#include <QStackedLayout>
#include "../repo/FileRepository.h"
#include "../service/service.h"
#include "../adoptList/CSVAdoptionList.h"
#include "../adoptList/HTMLAdoptionList.h"
#include "ModeSelectionWidget.h"
#include "AdminWidget.h"
#include "UserWidget.h"

class MainWindow : public QWidget {
Q_OBJECT

private:
    QStackedLayout* stackLayout;
    ModeSelectionWidget* modeSelector;
    AdminWidget* adminWidget = nullptr;
    UserWidget* userWidget = nullptr;

    void initServiceOnce(AdoptionFormat format);
    void initUserMode();

    bool serviceInitialized = false;
    AdoptionFormat selectedFormat = AdoptionFormat::CSV;

    FileRepository repo;
    std::unique_ptr<AdoptionList> list;
    std::unique_ptr<Service> service;

    void setupConnections();
    void initAdminMode();
    void goBack();

public:
    explicit MainWindow(QWidget* parent = nullptr);
};
