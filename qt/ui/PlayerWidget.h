#pragma once

#include <memory>

#include <QLabel>
#include <QPushButton>
#include <QWidget>

#include "OpenGLWidget.h"
#include "IPlayer.h"
#include "IOpenFileListener.h"

class PlayerWidget final : public QWidget {
    Q_OBJECT
public:
    explicit PlayerWidget(QWidget* parent, std::shared_ptr<av::IPlayer> player);
    ~PlayerWidget() override;
private:
    class OpenFileListener final : public av::IOpenFileListener {
    public:
        explicit OpenFileListener(PlayerWidget* playerWidget);
        ~OpenFileListener() override;
        void NotifyOpenFileSuccess(int width, int height) override;
    private:
        PlayerWidget* m_playerWidget;
    };
private:
    OpenGLWidget* m_glWidget{nullptr};

    std::shared_ptr<av::IPlayer> m_player;
};
