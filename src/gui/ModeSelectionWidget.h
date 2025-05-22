#pragma once
#include <QWidget>
#include <QPushButton>
#include <QComboBox>

enum class AdoptionFormat { CSV, HTML };

class ModeSelectionWidget : public QWidget {
Q_OBJECT

private:
    QComboBox* formatBox;
    QPushButton* adminButton;
    QPushButton* userButton;

public:
    explicit ModeSelectionWidget(QWidget* parent = nullptr);
    AdoptionFormat selectedFormat() const;

signals:
    void startAdmin(AdoptionFormat format);
    void startUser(AdoptionFormat format);
};
