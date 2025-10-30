#pragma once

#include <memory>

#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include <QOpenGLWidget>

#include "IPlayer.h"
#include "IOpenFileListener.h"

class PlayerWidget final : public QOpenGLWidget {
    Q_OBJECT
public:
    explicit PlayerWidget(QWidget* parent, std::shared_ptr<av::IPlayer> player);
    ~PlayerWidget() override;

    void SetVideoSourceSize(int w, int h);
private:
    class OpenFileListener final : public av::IOpenFileListener {
    public:
        explicit OpenFileListener(PlayerWidget* playerWidget);
        ~OpenFileListener() override;
        void NotifyOpenFileSuccess(int width, int height) override;
    private:
        PlayerWidget* m_playerWidget;
    };
protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
private:
    void recalcViewport(int fbW, int fbH);
private:
    std::shared_ptr<av::IPlayer> m_player;

    std::shared_ptr<av::IVideoDisplayView> m_videoDisplayView;

    int m_videoW{0}, m_videoH{0};
    int m_viewX{0}, m_viewY{0}, m_viewW{0}, m_viewH{0};
};
