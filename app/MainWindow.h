#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() = default;

private slots:
    void onCalculateButtonClicked();

private:
    void setupUI();
    void setupConnections();

    // UI 组件
    QWidget* m_centralWidget;
    QVBoxLayout* m_mainLayout;
    QLabel* m_titleLabel;
    QLabel* m_currentDateLabel;
    QLabel* m_resultLabel;
    QPushButton* m_calculateButton;
    QHBoxLayout* m_buttonLayout;
}; 