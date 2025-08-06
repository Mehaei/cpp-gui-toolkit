#include "UuidWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QUuid>
#include <QClipboard>
#include <QApplication>

UuidWidget::UuidWidget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 32, 32, 32);
    layout->setSpacing(24);

    m_btnGenerate = new QPushButton("生成UUID", this);
    m_btnGenerate->setMinimumWidth(120);
    m_btnGenerate->setStyleSheet("QPushButton { font-size: 16px; padding: 8px 24px; border-radius: 6px; background: #2ecc71; color: #fff; }");
    layout->addWidget(m_btnGenerate, 0, Qt::AlignLeft);

    m_result = new QLabel("点击按钮生成UUID", this);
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

    connect(m_btnGenerate, &QPushButton::clicked, this, &UuidWidget::onGenerateClicked);
    connect(m_btnCopy, &QPushButton::clicked, this, &UuidWidget::onCopyClicked);
}

void UuidWidget::onGenerateClicked() {
    QString uuid = QUuid::createUuid().toString(QUuid::WithoutBraces);
    m_result->setText(uuid);
}

void UuidWidget::onCopyClicked() {
    QApplication::clipboard()->setText(m_result->text());
} 