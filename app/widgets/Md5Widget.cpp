#include "Md5Widget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QCryptographicHash>
#include <QClipboard>
#include <QApplication>

Md5Widget::Md5Widget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 32, 32, 32);
    layout->setSpacing(24);

    m_input = new QLineEdit(this);
    m_input->setPlaceholderText("输入字符串");
    m_input->setText("hello world");
    m_input->setMinimumWidth(200);
    m_input->setMaximumWidth(400);
    m_input->setStyleSheet("QLineEdit { font-size: 16px; padding: 8px; border-radius: 6px; }");

    m_btnHash = new QPushButton("生成MD5", this);
    m_btnHash->setMinimumWidth(100);
    m_btnHash->setStyleSheet("QPushButton { font-size: 16px; padding: 8px 24px; border-radius: 6px; background: #2ecc71; color: #fff; }");

    auto* inputLayout = new QHBoxLayout;
    inputLayout->addWidget(m_input);
    inputLayout->addWidget(m_btnHash);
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

    connect(m_btnHash, &QPushButton::clicked, this, &Md5Widget::onHashClicked);
    connect(m_btnCopy, &QPushButton::clicked, this, &Md5Widget::onCopyClicked);
}

void Md5Widget::onHashClicked() {
    QString text = m_input->text();
    QByteArray hash = QCryptographicHash::hash(text.toUtf8(), QCryptographicHash::Md5).toHex();
    m_result->setText(hash);
}

void Md5Widget::onCopyClicked() {
    QApplication::clipboard()->setText(m_result->text());
} 