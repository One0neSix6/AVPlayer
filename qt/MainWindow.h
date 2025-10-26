#pragma once

#include <memory>

#include <QMainWindow>
#include <QSlider>

#include "ui/ControllerWidget.h"
#include "ui/PlayerWidget.h"
#include "IPlayer.h"
#include "GLContext.h"

class MainWindow final : public QWidget {
    Q_OBJECT
public:
    MainWindow();
    ~MainWindow() override;
protected:
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
private slots:
    void onSliderReleased();
private:
    class PlayBackListener final : public av::IPlaybackListener {
    public:
        explicit PlayBackListener(MainWindow* mainWindow);
        ~PlayBackListener() override;
        void NotifyPlaybackTimeChange(double timestamp, double duration) override;
    private:
        MainWindow* m_mainWindow{nullptr};
    };
private:
    PlayerWidget* m_playerWidget{nullptr};
    ControllerWidget* m_controllerWidget{nullptr};
    QSlider* m_progressSlider{nullptr};

    std::shared_ptr<av::IPlayer> m_player;

    av::GLContext m_sharedContext;
    // 拖动进度条时播放回调不更新进度条 value 值
    bool m_userSeeking = false;
};
