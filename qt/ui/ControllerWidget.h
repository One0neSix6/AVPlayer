#pragma once

#include <QLabel>
#include <QPushButton>
#include <QWidget>

#include "IPlayer.h"

class ControllerWidget final : public QWidget {
    Q_OBJECT
public:
    explicit ControllerWidget(QWidget* parent, std::shared_ptr<av::IPlayer> player);
    ~ControllerWidget() override = default;
private slots:
    void onImportButtonClicked();
    void onPlayButtonClicked();


    void onExportButtonClicked();
    void onVideoFilterFlipVerticalButtonClicked();
    void onVideoFilterGrayButtonClicked();
    void onVideoFilterInvertButtonClicked();
private:
    void RemoveAllVideoFilter();
    void SetButtonsEnabled(bool enabled);
private:
    QPushButton* m_buttonImport{nullptr};
    QPushButton* m_buttonPlay{nullptr};
    QPushButton* m_buttonExport{nullptr};
    QPushButton* m_buttonVideoFilterFlipVertical{nullptr};
    QPushButton* m_buttonVideoFilterGray{nullptr};
    QPushButton* m_buttonVideoFilterInvert{nullptr};
    QPushButton* m_buttonExportPath{nullptr};
    QString m_exportPath;

    std::shared_ptr<av::IPlayer> m_player;
};
