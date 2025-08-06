#pragma once
#include <QWidget>

class QPushButton;
class QLabel;
class QHBoxLayout;

class UuidWidget : public QWidget {
    Q_OBJECT
public:
    explicit UuidWidget(QWidget* parent = nullptr);

private slots:
    void onGenerateClicked();
    void onCopyClicked();

private:
    QPushButton* m_btnGenerate;
    QLabel* m_result;
    QPushButton* m_btnCopy;
    QHBoxLayout* m_resultLayout;
}; 