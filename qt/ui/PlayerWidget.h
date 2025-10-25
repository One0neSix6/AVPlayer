#pragma once

#include <memory>

#include <QLabel>
#include <QPushButton>
#include <QWidget>

#include "OpenGLWidget.h"
#include "IPlayer.h"

class PlayerWidget final : public QWidget {
    Q_OBJECT
public:
    explicit PlayerWidget(QWidget* parent, std::shared_ptr<av::IPlayer> player);
    ~PlayerWidget() override;
private:
    OpenGLWidget* m_glWidget{nullptr};

    std::shared_ptr<av::IPlayer> m_player;
};
