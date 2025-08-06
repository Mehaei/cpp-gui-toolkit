/*
 * @Author: 胖胖很瘦
 * @Date: 2025-08-06 16:32:51
 * @LastEditors: 胖胖很瘦
 * @LastEditTime: 2025-08-06 18:09:57
 */
#include "TimestampWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDateTimeEdit>
#include <QPushButton>
#include <QLabel>
#include <QDateTime>
#include <QClipboard>
#include <QApplication>

TimestampWidget::TimestampWidget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 32, 32, 32);
    layout->setSpacing(24);

    m_timeEdit = new QDateTimeEdit(QDateTime::currentDateTime(), this);
    m_timeEdit->setDisplayFormat("yyyy-MM-dd HH:mm:ss");
    m_timeEdit->setMinimumWidth(200);
    m_timeEdit->setMaximumWidth(300);
    m_timeEdit->setCalendarPopup(true);
    m_timeEdit->setStyleSheet("QDateTimeEdit { font-size: 16px; padding: 8px; border-radius: 6px; }");

    m_btnNow = new QPushButton("当前时间", this);
    m_btnNow->setStyleSheet("QPushButton { font-size: 14px; padding: 6px 18px; border-radius: 6px; background: #95a5a6; color: #fff; }");
    m_btnNow->setMaximumWidth(100);

    m_btnConvert = new QPushButton("转为时间戳", this);
    m_btnConvert->setMinimumWidth(120);
    m_btnConvert->setStyleSheet("QPushButton { font-size: 16px; padding: 8px 24px; border-radius: 6px; background: #2ecc71; color: #fff; }");

    auto* inputLayout = new QHBoxLayout;
    inputLayout->addWidget(m_timeEdit);
    inputLayout->addWidget(m_btnNow);
    inputLayout->addWidget(m_btnConvert);
    inputLayout->addStretch();
    layout->addLayout(inputLayout);

    m_result = new QLabel("结果将在这里显示", this);
    m_result->setWordWrap(true);
    m_result->setStyleSheet("QLabel { font-size: 16px; background: #f4f8fb; border-radius: 8px; border: 1.5px solid #e1e4e8; padding: 16px; color: #34495e; }");
    m_btnCopy = new QPushButton("复制", this);
    m_btnCopy->setStyleSheet("QPushButton { font-size: 14px; padding: 6px 18px; border-radius: 6px; background: #3498db; color: #fff; }");
    m_btnCopy->setMaximumWidth(60);

    m_resultLayout = new QHBoxLayout;
    m_resultLayout->addWidget(m_result);
    m_resultLayout->addWidget(m_btnCopy);
    m_resultLayout->addStretch();
    layout->addLayout(m_resultLayout);
    layout->addStretch();

    connect(m_btnConvert, &QPushButton::clicked, this, &TimestampWidget::onConvertClicked);
    connect(m_btnNow, &QPushButton::clicked, this, &TimestampWidget::onNowClicked);
    connect(m_btnCopy, &QPushButton::clicked, this, &TimestampWidget::onCopyClicked);
}

void TimestampWidget::onConvertClicked() {
    QDateTime dt = m_timeEdit->dateTime();
    m_result->setText(QString::number(dt.toSecsSinceEpoch()));
}

void TimestampWidget::onNowClicked() {
    m_timeEdit->setDateTime(QDateTime::currentDateTime());
}

void TimestampWidget::onCopyClicked() {
    QApplication::clipboard()->setText(m_result->text());
} 