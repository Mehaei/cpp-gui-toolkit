#include "MainWindow.h"
#include "widgets/Md5Widget.h"
#include "widgets/UuidWidget.h"
#include "widgets/TimestampWidget.h"
#include <QHBoxLayout>
#include <QTreeWidget>
#include <QStackedWidget>
#include <QApplication>
#include <QScreen>
#include <QMap>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    setupConnections();
    setWindowTitle("C++ GUI Toolkit");
    resize(800, 520);
    if (auto screen = QApplication::primaryScreen()) {
        QRect screenGeometry = screen->geometry();
        int x = (screenGeometry.width() - width()) / 2;
        int y = (screenGeometry.height() - height()) / 2;
        move(x, y);
    }
}

void MainWindow::setupUI()
{
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);
    auto* mainLayout = new QHBoxLayout(m_centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 左侧树形菜单
    m_menuTree = new QTreeWidget(this);
    m_menuTree->setHeaderHidden(true);
    m_menuTree->setFixedWidth(200);
    m_menuTree->setStyleSheet(
        "QTreeWidget { background: #23272e; color: #fff; border: none; font-size: 16px; }"
        "QTreeWidget::item:selected { background: #2ecc71; color: #fff; border-radius: 6px; }"
        "QTreeWidget::item { padding: 12px 8px; margin: 4px; border-radius: 6px; }"
    );
    mainLayout->addWidget(m_menuTree);

    // 右侧内容区
    m_stackWidget = new QStackedWidget(this);
    mainLayout->addWidget(m_stackWidget, 1);

    // 工具页面
    m_md5Widget = new Md5Widget(this);
    m_uuidWidget = new UuidWidget(this);
    m_timestampWidget = new TimestampWidget(this);

    // 添加分组和工具项
    addToolPage("加密/编码", "MD5加密", m_md5Widget);
    addToolPage("生成器", "UUID生成", m_uuidWidget);
    addToolPage("时间工具", "时间转时间戳", m_timestampWidget);

    m_menuTree->expandAll();
    // 默认选中第一个工具
    auto* firstItem = m_menuTree->topLevelItem(0)->child(0);
    m_menuTree->setCurrentItem(firstItem);
    m_stackWidget->setCurrentIndex(0);
}

void MainWindow::setupConnections()
{
    connect(m_menuTree, &QTreeWidget::itemClicked, this, &MainWindow::handleMenuItemClicked);
}

void MainWindow::addToolPage(const QString& group, const QString& name, QWidget* page)
{
    // 查找分组
    QTreeWidgetItem* groupItem = nullptr;
    for (int i = 0; i < m_menuTree->topLevelItemCount(); ++i) {
        if (m_menuTree->topLevelItem(i)->text(0) == group) {
            groupItem = m_menuTree->topLevelItem(i);
            break;
        }
    }
    if (!groupItem) {
        groupItem = new QTreeWidgetItem(m_menuTree, QStringList() << group);
    }
    auto* toolItem = new QTreeWidgetItem(groupItem, QStringList() << name);
    int pageIndex = m_stackWidget->addWidget(page);
    m_itemToPageIndex[toolItem] = pageIndex;
}

void MainWindow::handleMenuItemClicked(QTreeWidgetItem* item, int column)
{
    if (m_itemToPageIndex.contains(item)) {
        m_stackWidget->setCurrentIndex(m_itemToPageIndex[item]);
    }
} 