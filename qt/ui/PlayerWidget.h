#pragma once

#include <memory>

#include <QLabel>
#include <QPushButton>
#include <QWidget>

class PlayerWidget final : public QWidget {
    Q_OBJECT
public:
    explicit PlayerWidget(QWidget* parent);
    ~PlayerWidget() override;
};
