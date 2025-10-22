#pragma once

#include <QLabel>
#include <QPushButton>
#include <QWidget>

class ControllerWidget final : public QWidget {
    Q_OBJECT
public:
    explicit ControllerWidget(QWidget* parent);
    ~ControllerWidget() override = default;
private slots:
    void onImportButtonClicked();
    void onPlayButtonClicked();
    void onExportButtonClicked();
    void onVideoFilterFlipVerticalButtonClicked();
    void onVideoFilterGrayButtonClicked();
    void onVideoFilterInvertButtonClicked();
private:
    QPushButton* m_buttonImport{nullptr};
    QPushButton* m_buttonPlay{nullptr};
    QPushButton* m_buttonExport{nullptr};
    QPushButton* m_buttonVideoFilterFlipVertical{nullptr};
    QPushButton* m_buttonVideoFilterGray{nullptr};
    QPushButton* m_buttonVideoFilterInvert{nullptr};
};
