#pragma once
#include <QWidget>

class QLineEdit;
class QPushButton;
class QLabel;
class QHBoxLayout;

class Md5Widget : public QWidget {
    Q_OBJECT
public:
    explicit Md5Widget(QWidget* parent = nullptr);

private slots:
    void onHashClicked();
    void onCopyClicked();

private:
    QLineEdit* m_input;
    QPushButton* m_btnHash;
    QLabel* m_result;
    QPushButton* m_btnCopy;
    QHBoxLayout* m_resultLayout;
}; 