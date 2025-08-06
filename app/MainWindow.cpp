#include "MainWindow.h"
#include "../lib/date_utils.h"
#include <QApplication>
#include <QScreen>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    setupConnections();
    
    // 设置窗口标题
    setWindowTitle("C++ GUI Toolkit - 日期计算器");
    
    // 设置窗口大小
    resize(400, 300);
    
    // 居中显示窗口
    if (auto screen = QApplication::primaryScreen()) {
        QRect screenGeometry = screen->geometry();
        int x = (screenGeometry.width() - width()) / 2;
        int y = (screenGeometry.height() - height()) / 2;
        move(x, y);
    }
}

void MainWindow::setupUI()
{
    // 创建中央部件
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);
    
    // 创建主布局
    m_mainLayout = new QVBoxLayout(m_centralWidget);
    m_mainLayout->setSpacing(20);
    m_mainLayout->setContentsMargins(30, 30, 30, 30);
    
    // 创建标题标签
    m_titleLabel = new QLabel("C++ GUI 工具箱", this);
    m_titleLabel->setAlignment(Qt::AlignCenter);
    m_titleLabel->setStyleSheet(
        "QLabel { "
        "font-size: 24px; "
        "font-weight: bold; "
        "color: #2c3e50; "
        "margin-bottom: 10px; "
        "}"
    );
    m_mainLayout->addWidget(m_titleLabel);
    
    // 创建当前日期标签
    m_currentDateLabel = new QLabel(this);
    m_currentDateLabel->setAlignment(Qt::AlignCenter);
    m_currentDateLabel->setStyleSheet(
        "QLabel { "
        "font-size: 16px; "
        "color: #34495e; "
        "padding: 10px; "
        "background-color: #ecf0f1; "
        "border-radius: 5px; "
        "}"
    );
    m_mainLayout->addWidget(m_currentDateLabel);
    
    // 更新当前日期显示
    QString currentDate = DateUtils::getCurrentDateString();
    m_currentDateLabel->setText(QString("当前日期: %1").arg(currentDate));
    
    // 创建按钮布局
    m_buttonLayout = new QHBoxLayout();
    m_buttonLayout->setAlignment(Qt::AlignCenter);
    
    // 创建计算按钮
    m_calculateButton = new QPushButton("计算 3 天后日期", this);
    m_calculateButton->setStyleSheet(
        "QPushButton { "
        "font-size: 16px; "
        "padding: 12px 24px; "
        "background-color: #3498db; "
        "color: white; "
        "border: none; "
        "border-radius: 6px; "
        "min-width: 150px; "
        "}"
        "QPushButton:hover { "
        "background-color: #2980b9; "
        "}"
        "QPushButton:pressed { "
        "background-color: #21618c; "
        "}"
    );
    m_buttonLayout->addWidget(m_calculateButton);
    
    m_mainLayout->addLayout(m_buttonLayout);
    
    // 创建结果显示标签
    m_resultLabel = new QLabel("点击按钮计算日期", this);
    m_resultLabel->setAlignment(Qt::AlignCenter);
    m_resultLabel->setStyleSheet(
        "QLabel { "
        "font-size: 16px; "
        "color: #27ae60; "
        "padding: 15px; "
        "background-color: #d5f4e6; "
        "border: 2px solid #27ae60; "
        "border-radius: 8px; "
        "margin-top: 10px; "
        "}"
    );
    m_mainLayout->addWidget(m_resultLabel);
    
    // 添加弹性空间
    m_mainLayout->addStretch();
}

void MainWindow::setupConnections()
{
    connect(m_calculateButton, &QPushButton::clicked, 
            this, &MainWindow::onCalculateButtonClicked);
}

void MainWindow::onCalculateButtonClicked()
{
    // 调用日期工具库计算 3 天后的日期
    QString resultDate = DateUtils::addDaysToCurrent(3);
    QString currentDate = DateUtils::getCurrentDateString();
    
    QString resultText = QString("当前日期: %1\n3 天后日期: %2")
                        .arg(currentDate)
                        .arg(resultDate);
    
    m_resultLabel->setText(resultText);
    
    // 更新按钮文本
    m_calculateButton->setText("重新计算");
} 