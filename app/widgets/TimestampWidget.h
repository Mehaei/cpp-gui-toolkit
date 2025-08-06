/*
 * @Author: 胖胖很瘦
 * @Date: 2025-08-06 16:32:42
 * @LastEditors: 胖胖很瘦
 * @LastEditTime: 2025-08-06 16:33:01
 */
#pragma once
#include <QWidget>

class QDateTimeEdit;
class QPushButton;
class QLabel;
class QHBoxLayout;

class TimestampWidget : public QWidget {
    Q_OBJECT
public:
    explicit TimestampWidget(QWidget* parent = nullptr);

private slots:
    void onConvertClicked();
    void onNowClicked();
    void onCopyClicked();

private:
    QDateTimeEdit* m_timeEdit;
    QPushButton* m_btnConvert;
    QPushButton* m_btnNow;
    QLabel* m_result;
    QPushButton* m_btnCopy;
    QHBoxLayout* m_resultLayout;
}; 